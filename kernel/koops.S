.section .text
.global koops_entry
.type koops_entry, @function

koops_entry:
    subq $8, %rsp
    call koops_stub
    addq $8, %rsp
    ret

.size koops_entry, .-koops_entry

.section .note.GNU-stack,"",@progbits