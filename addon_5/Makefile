
ifneq ($(KERNELRELEASE),)
include Kbuild
else
# normal makefile
KDIR ?= /lib/modules/`uname -r`/build

default:
	$(MAKE) -C $(KDIR) M="$(CURDIR)" modules
clean:
	$(MAKE) -C $(KDIR) M="$(CURDIR)" clean
endif
