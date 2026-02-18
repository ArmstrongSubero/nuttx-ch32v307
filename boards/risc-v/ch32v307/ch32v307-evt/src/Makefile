include $(TOPDIR)/Make.defs

CSRCS = ch32v307_bringup.c ch32v307_boot.c

ifeq ($(CONFIG_BOARDCTL),y)
CSRCS += ch32v307_appinit.c
endif

include $(TOPDIR)/boards/Board.mk
