DESCRIPTION = "Kernel module that test workqueue"
SECTION = "user/modules"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-2.0-only;md5=801f80980d171dd6425610833a22dbe6"

SRC_URI = " \
        file://workqueue_module.c \
	    file://Makefile \
        "

S = "${WORKDIR}"

inherit module

ENABLE_MODULE_AUTOLOAD = "workqueue_module"
