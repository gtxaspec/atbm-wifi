# thingino: include staged .config so CPTCFG_CFG80211 is set in the kbuild M= path
-include $(M)/.config
ifneq ($(ATBM_BUILD_IN_KERNEL),y)
-include $(WIFI_PROJ_DIR)/.config
endif


# 6.13+ hands external modules a src relative to the module dir, not to srctree
k-dir:=$(if $(filter /%,$(src)),$(src),$(if $(wildcard $(srctree)/$(src)/../include/linux/compat-2.6.h),$(srctree)/$(src),$(abspath $(src))))
NOSTDINC_FLAGS := -I$(k-dir)/../include/ \
	-include $(k-dir)/../include/linux/compat-2.6.h \
	-DCOMPAT_STATIC 
	
ifeq ($(CONFIG_CPTCFG_CFG80211),y)
NOSTDINC_FLAGS +=	-I$(k-dir)/../include/backport-include \
	-I$(k-dir)/../include/uapi 
endif

KBUILD_CFLAGS += -Wno-error \
	-Wno-error=vla \
	-Wno-error=unused-function \
	-Wno-error=strict-prototypes
#	-Wno-error=date-time 
#	-Wno-error=incompatible-pointer-types


ifeq ($(CONFIG_CPTCFG_CFG80211),y)
CPTCFG_CFG80211=m
endif
# SPDX-License-Identifier: GPL-2.0
#ccflags-$(CONFIG_WIFI6) += -DCONFIG_ATBM_HE
ccflags-y += -DCONFIG_ATBM_HE
ccflags-$(CONFIG_CPTCFG_CFG80211) += -DCONFIG_CPTCFG_CFG80211=1 
ccflags-$(CONFIG_CPTCFG_CFG80211) += -DCPTCFG_CFG80211=1
ccflags-$(CONFIG_CPTCFG_CFG80211_WEXT) += -DCONFIG_CPTCFG_CFG80211_WEXT=1 -DCPTCFG_CFG80211_WEXT=1 -DCONFIG_WEXT_CORE=1 -DCONFIG_WEXT_PROC=1 -DCONFIG_WEXT_SPY=1 -DCONFIG_WEXT_PRIV=1
#CONFIG_CPTCFG_CFG80211_COUNTRY_CODE
ifneq ($(COUNTRY_CODE),)
ccflags-y += -DCONFIG_CPTCFG_CFG80211_COUNTRY_CODE
endif

obj-$(CPTCFG_CFG80211) += cfg80211.o

obj-$(CPTCFG_LIB80211) += lib80211.o
obj-$(CPTCFG_LIB80211_CRYPT_WEP) += lib80211_crypt_wep.o
obj-$(CPTCFG_LIB80211_CRYPT_CCMP) += lib80211_crypt_ccmp.o
obj-$(CPTCFG_LIB80211_CRYPT_TKIP) += lib80211_crypt_tkip.o

obj-$(CONFIG_WEXT_CORE) += wext-core.o
obj-$(CONFIG_WEXT_PROC) += wext-proc.o
obj-$(CONFIG_WEXT_SPY) += wext-spy.o
obj-$(CONFIG_WEXT_PRIV) += wext-priv.o

cfg80211-y += core.o sysfs.o radiotap.o util.o reg.o scan.o nl80211.o
cfg80211-y += mlme.o ibss.o sme.o chan.o ethtool.o mesh.o ap.o trace.o ocb.o
cfg80211-y += pmsr.o 
cfg80211-y += backport-5.2.o backport-4.18.o backport-4.7.o  backport-4.0.o compat-3.7.o backport-genetlink.o
cfg80211-$(CONFIG_OF) += of.o
cfg80211-$(CONFIG_CPTCFG_CFG80211_DEBUGFS) += debugfs.o
cfg80211-$(CONFIG_CPTCFG_CFG80211_WEXT) += wext-compat.o wext-sme.o
cfg80211-$(COUNTRY_CODE) += regdb.o

CFLAGS_trace.o := -I$(src)

cfg80211-$(CPTCFG_CFG80211_USE_KERNEL_REGDB_KEYS) += shipped-certs.o
ifneq ($(CPTCFG_CFG80211_EXTRA_REGDB_KEYDIR),)
cfg80211-y += extra-certs.o
endif

$(obj)/shipped-certs.c: $(wildcard $(src)/certs/*.hex)
	@$(kecho) "  GEN     $@"
	@(echo '#include "reg.h"'; \
	  echo 'const u8 shipped_regdb_certs[] = {'; \
	  echo | cat - $^ ; \
	  echo '};'; \
	  echo 'unsigned int shipped_regdb_certs_len = sizeof(shipped_regdb_certs);'; \
	 ) > $@

$(obj)/extra-certs.c: $(CPTCFG_CFG80211_EXTRA_REGDB_KEYDIR:"%"=%) \
		      $(wildcard $(CPTCFG_CFG80211_EXTRA_REGDB_KEYDIR:"%"=%)/*.x509)
	@$(kecho) "  GEN     $@"
	@(set -e; \
	  allf=""; \
	  for f in $^ ; do \
	      test -f $$f || continue;\
	      # similar to hexdump -v -e '1/1 "0x%.2x," "\n"' \
	      thisf=$$(od -An -v -tx1 < $$f | \
	                   sed -e 's/ /\n/g' | \
	                   sed -e 's/^[0-9a-f]\+$$/\0/;t;d' | \
	                   sed -e 's/^/0x/;s/$$/,/'); \
	      # file should not be empty - maybe command substitution failed? \
	      test ! -z "$$thisf";\
	      allf=$$allf$$thisf;\
	  done; \
	  ( \
	      echo '#include "reg.h"'; \
	      echo 'const u8 extra_regdb_certs[] = {'; \
	      echo "$$allf"; \
	      echo '};'; \
	      echo 'unsigned int extra_regdb_certs_len = sizeof(extra_regdb_certs);'; \
	  ) > $@)

clean-files += shipped-certs.c extra-certs.c
