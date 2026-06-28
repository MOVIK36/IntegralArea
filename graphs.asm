section .data
    one dq 1.0 ; for f1
    two dq 2.0 ; for f1
    n_two dq -2.0 ; for f2
    eight dq 8.0 ; for f2
    n_five dq -5.0 ; for f3

section .text
global f1
global f2
global f3

; f1 = e^x + 2.0
f1:
    push ebp
    mov ebp, esp

    fld qword[ebp + 8] ; st0 = x
    fldl2e ; st0 = log_2(e), st1 = x

    fmul ; st0 = x * log_2(e)
    ; e^x = 2^(x * log_2(e))
    ; но найти просто так 2 в степени нельзя
    ; f2xm1 работает на [-1.0; 1.0]
    ; fsacle только с целой частью
    ; потому разделяем x * log_2(e) на целую и дробную части - поотдельности возведем в степ и потом умн

    fld st0 ; st0 = x * log_2(e), st1 = x * log_2(e)
    frndint ; st0 = int(x * log_2(e)), st1 = x * log_2(e)
    fsub st1, st0 ; st0 = int(x * log_2(e)), st1 = frac(x * log_2(e))

    fxch ; st0 = frac(x * log_2(e)), st1 = int(x * log_2(e))

    ; f2xm1 st0 = 2^st0 - 1
    f2xm1 ; st0 = 2^(frac(x * log_2(e))) - 1, st1 = int(x * log_2(e))
    fld qword[one]
    faddp ; st0 = 2^(frac(x * log_2(e))), st1 = int(x * log_2(e))

    ; fscale st0 = st0 * 2^st1
    fscale ;st0 = e^x, st1 = int(x * log_2(e))

    fstp st1 ; st0 = e^x

    fld qword[two] ; st0 = 2.0, st1 = e^x
    faddp ; st0 = e^x + 2.0

    mov esp, ebp
    pop ebp
    ret

; f2 = -2x + 8
f2:
    push ebp
    mov ebp, esp

    fld qword[ebp + 8] ; st0 = x
    fld qword[n_two] ; st0 = -2.0, st1 = x

    fmulp ; st0 = -2x

    fld qword[eight] ; st0 = 8.0, st1 = -2x

    faddp ; st0 = -2x + 8.0

    mov esp, ebp
    pop ebp
    ret


; f3 = -5 / x
f3:
    push ebp
    mov ebp, esp

    fld qword[n_five] ; st0 = -5.0
    fld qword[ebp + 8] ; st0 = x, st1 = -5.0

    fdivp ; st0 = -5 / x

    mov esp, ebp
    pop ebp
    ret
