# LuarCPS Operating System

LuarCPS is a hobby OS created as a personal study project on operating systems in general. It is based on a custom kernel, Capixaba POSIX System (CPS), and is in the early stages of development.

## Compile and Run

It requires the Clang compiler and NASM assembler, in addition to QEMU to boot the kernel directly.

```console
$ make clear
$ make
$ make kern_run
$ make kern_debug
```