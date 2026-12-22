# Project Setup
ARCH ?= i386

# Targets
.PHONY: all build clear clean

all: build

build: kern_build

clear: kern_clear

clean: kern_clean

kern_run:
	@$(MAKE) -C ./kern run ARCH=$(ARCH)

kern_debug:
	@$(MAKE) -C ./kern debug ARCH=$(ARCH)

kern_build:
	@$(MAKE) -C ./kern ARCH=$(ARCH)

kern_clear:
	@$(MAKE) -C ./kern clear ARCH=$(ARCH)

kern_clean:
	@$(MAKE) -C ./kern clean ARCH=$(ARCH)