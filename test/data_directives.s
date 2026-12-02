# Data directives on their own line must be assembled, not treated as segments.
# Regression test for #18 (.string instead of .ascii, which is unsupported).
.text
addi x1, x0, 5

.data
.byte 1, 2, 3
msg: .string "hi"
.byte 1, 2, 3
.word 7
