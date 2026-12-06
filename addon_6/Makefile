
ifneq ($(KERNELRELEASE),)
include Kbuild
else
# normal makefile
KDIR ?= /lib/modules/`uname -r`/build
modules := hello1.ko hello2.ko

.PHONY: default clean
default:
	# Relink so a repeated build does not copy already stripped modules.
	$(RM) $(modules)
	$(MAKE) -C $(KDIR) M="$(CURDIR)" modules
	@set -e; for module in $(modules); do \
		cp "$$module" "$$module.unstripped"; \
	done
	$(CROSS_COMPILE)strip -g $(modules)

clean:
	$(MAKE) -C $(KDIR) M="$(CURDIR)" clean
	$(RM) $(addsuffix .unstripped,$(modules)) hello1.s hello2.s hello1.i hello2.i

%.s: %.c
	$(MAKE) -C $(KDIR) M="$(CURDIR)" $@

%.i: %.c
	$(MAKE) -C $(KDIR) M="$(CURDIR)" $@
endif
