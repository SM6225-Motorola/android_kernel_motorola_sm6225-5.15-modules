CONFIG_USE_MMI_CHARGER := y
all: modules

modules:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) modules $(KBUILD_OPTIONS)

modules_install:
	$(MAKE) INSTALL_MOD_STRIP=1 -C $(KERNEL_SRC) M=$(M) modules_install

%:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) $@ $(KBUILD_OPTIONS)

clean:
	rm -f *.o *.ko *.mod.c *.mod.o *~ .*.cmd Module.symvers
	rm -rf .tmp_versions

ifneq ($(filter m y, $(CONFIG_USE_MMI_CHARGER)),)
       KBUILD_EXTRA_SYMBOLS += $(KERNEL_SRC)/../sm6225-5.15-modules/motorola/drivers/power/mmi_charger/Module.symvers
endif
