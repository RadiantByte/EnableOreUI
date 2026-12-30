.section .text,"ax",%progbits
.p2align 2
.type enable_oreui_init,%function
enable_oreui_init:
    stp x29, x30, [sp, #-32]!
    mov x29, sp
    stp x19, x20, [sp, #16]
    adr x0, .Lpattern
    adr x1, .Lmodule
    bl pl_resolve_signature
    cbz x0, .Ldone
    mov x19, x0
    adr x1, .Ltrue_return
    adr x2, .Lgate
    bl pl_patch_write_hex
    tbz w0, #0, .Ldone
    add x0, x19, #0xf0
    adr x1, .Ltrue
    adr x2, .Lconstant
    bl pl_patch_write_hex
    tbnz w0, #0, .Ldone
    adr x0, .Lgate
    bl pl_patch_revert
.Ldone:
    ldp x19, x20, [sp, #16]
    ldp x29, x30, [sp], #32
    ret
.size enable_oreui_init, .-enable_oreui_init
.Lmodule:
    .asciz "libminecraftpe.so"
.Lgate:
    .asciz "EnableOreUI.main-menu.gate"
.Lconstant:
    .asciz "EnableOreUI.main-menu.constant"
.Ltrue_return:
    .asciz "20 00 80 52 C0 03 5F D6"
.Ltrue:
    .asciz "20 00 80 52"
.Lpattern:
    .asciz "? ? ? A9 F3 0B 00 F9 FD 03 00 91 F3 03 00 AA 00 18 40 F9 ? ? ? B4 08 00 40 F9 08 19 40 F9 00 01 3F D6 ? ? ? 36 E0 03 1F 2A F3 0B 40 F9 FD 7B C2 A8 C0 03 5F D6 60 22 40 F9 01 5D 80 52 08 00 40 F9 08 75 40 F9 00 01 3F D6 33 1C 40 F2 ? ? ? 54 ? ? ? ? 1F 08 00 71 E8 17 9F 1A 7F 02 00 F1 E9 07 9F 1A 20 01 08 0A F3 0B 40 F9 FD 7B C2 A8 C0 03 5F D6 7F 02 00 F1 E9 07 9F 1A 20 01 08 0A F3 0B 40 F9 FD 7B C2 A8 C0 03 5F D6 ? ? ? ? ? ? ? ? FD 7B BE A9 F3 0B 00 F9 FD 03 00 91 F3 03 00 AA 00 02 80 52 ? ? ? ? 69 12 40 79 ? ? ? ? ? ? ? 91 08 00 00 F9 09 10 00 79 F3 0B 40 F9 FD 7B C2 A8 C0 03 5F D6 ? ? ? ? ? ? ? 91 28 00 00 F9 08 10 40 79 28 10 00 79 C0 03 5F D6 C0 03 5F D6 ? ? ? ? E0 03 1F 2A C0 03 5F D6 E8 03 00 AA 00 18 40 F9"
.section .init_array,"aw",%init_array
.p2align 3
.quad enable_oreui_init
.section .note.GNU-stack,"",%progbits
