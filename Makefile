TOOLCHAIN    := $(OO_PS4_TOOLCHAIN)
GHSDK        := $(GOLDHEN_SDK)
PROJDIR      := $(shell pwd)
MENUDIR      := $(PROJDIR)/gtaPayload

INTDIR       := $(PROJDIR)/build
TARGET       := gtav_menu_157.prx

LIBS         := -lc -lkernel -lc++ -lScePad -lSceLibcInternal
CC           := clang
CXX          := clang++
LD           := ld.lld
CREATE_FSELF := $(TOOLCHAIN)/bin/linux/create-fself

GH_SCRIPT    := $(shell find $(GHSDK) -name "plugin.x" | head -n 1)
GH_CRT       := $(shell find $(GHSDK) -name "crtprx.*" | head -n 1)
ifeq ($(GH_SCRIPT),)
GH_SCRIPT    := $(TOOLCHAIN)/link.x
endif

CFLAGS       := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -I$(MENUDIR)/include -I$(PROJDIR)/include -I$(GHSDK)/include -I$(TOOLCHAIN)/include -I$(TOOLCHAIN)/include/c++/v1 -O2 -w
CXXFLAGS     := $(CFLAGS) -std=c++17
LDFLAGS      := -m elf_x86_64 -pie --export-dynamic --version-script=export.map --script $(GH_SCRIPT) --eh-frame-hdr -L$(GHSDK) -L$(TOOLCHAIN)/lib $(LIBS)
CFILES       := $(wildcard $(MENUDIR)/source/*.c) $(wildcard $(GHSDK)/source/*.c)
CXXFILES     := $(wildcard $(MENUDIR)/source/*.cpp)

OBJS         := $(INTDIR)/crtprx.o $(patsubst %.c, $(INTDIR)/%.o, $(notdir $(CFILES))) $(patsubst %.cpp, $(INTDIR)/%.o, $(notdir $(CXXFILES)))

VPATH        := $(MENUDIR)/source:$(GHSDK)/source

all: $(TARGET)

$(TARGET): $(INTDIR) $(OBJS)
	$(LD) $(OBJS) -o $(INTDIR)/output.elf $(LDFLAGS)
	$(CREATE_FSELF) -in=$(INTDIR)/output.elf --lib=$(TARGET) --paid=0x3800000000000011

$(INTDIR)/crtprx.o: $(GH_CRT)
	$(CC) $(CFLAGS) -c $< -o $@

$(INTDIR)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(INTDIR)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(INTDIR):
	mkdir -p $(INTDIR)

clean:
	rm -rf $(TARGET) $(INTDIR)
