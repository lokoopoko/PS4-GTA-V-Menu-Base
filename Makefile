TOOLCHAIN    := $(OO_PS4_TOOLCHAIN)
PROJDIR      := $(shell pwd)
MENUDIR      := $(PROJDIR)/gtaPayload

INTDIR       := $(PROJDIR)/build
TARGET       := gtav_menu_157.prx

LIBS         := -lc -lkernel -lc++ -lScePad -lSceLibcInternal
CC           := clang
CXX          := clang++
LD           := ld.lld
CREATE_FSELF := $(TOOLCHAIN)/bin/linux/create-fself

CFLAGS       := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -I$(MENUDIR)/include -I$(PROJDIR)/include -I$(TOOLCHAIN)/include -I$(TOOLCHAIN)/include/c++/v1 -O2 -w
CXXFLAGS     := $(CFLAGS) -std=c++17
LDFLAGS      := -m elf_x86_64 -pie -z muldefs --export-dynamic -e module_start --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib $(LIBS) $(TOOLCHAIN)/lib/crtlib.o
SFILES       := $(wildcard $(MENUDIR)/source/*.s)
CFILES       := $(wildcard $(MENUDIR)/source/*.c)
CXXFILES     := $(wildcard $(MENUDIR)/source/*.cpp)

OBJS         := $(patsubst %.s, $(INTDIR)/%.o, $(notdir $(SFILES))) $(patsubst %.c, $(INTDIR)/%.o, $(notdir $(CFILES))) $(patsubst %.cpp, $(INTDIR)/%.o, $(notdir $(CXXFILES)))

VPATH        := $(MENUDIR)/source

all: $(TARGET)

$(TARGET): $(INTDIR) $(OBJS)
	$(LD) $(OBJS) -o $(INTDIR)/output.elf $(LDFLAGS)
	ls -lh $(INTDIR)/output.elf
	$(CREATE_FSELF) -in=$(INTDIR)/output.elf --lib=$(TARGET) --paid=0x3800000000000011
	ls -lh $(TARGET)

$(INTDIR)/%.o: %.s
	$(CC) $(CFLAGS) -c $< -o $@

$(INTDIR)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(INTDIR)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(INTDIR):
	mkdir -p $(INTDIR)

clean:
	rm -rf $(TARGET) $(INTDIR)
