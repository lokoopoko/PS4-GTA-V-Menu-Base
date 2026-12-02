.intel_syntax noprefix
.text

.global module_start
.type module_start, @function
module_start:
    jmp main

.global module_stop
.type module_stop, @function
module_stop:
    xor eax, eax
    ret
