# CPS Kernel

This directory contains all source files for the CPS kernel.

## Source Tree:

| Directory | Description |
|:---------:|:------------|
| `arch` | Global directory for architectures<br>**NOTE:** *Currently, only the i386 architecture is supported.* |
| `boot` | Directory containing boot protocol parsers |
| `core` | Directory containing everything related to the architecture-agnostic kernel core |
| `inc/arch` | Directory containing headers for supported architectures |
| `inc/boot` | Directory containing headers for boot protocols |
| `inc/cps` | Directory containing the public kernel KPI |
| `inc/kern` | Directory containing headers for the architecture-agnostic kernel core |
