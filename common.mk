#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# GMS
PRODUCT_GMS_CLIENTID_BASE := android-xiaomi

# Kernel
PRODUCT_COPY_FILES += \
    kernel/xiaomi/sm6375/modules.systemdlkm_blocklist.msm.blair:$(TARGET_COPY_OUT_VENDOR_DLKM)/lib/modules/system_dlkm.modules.blocklist

# Soong namespaces
PRODUCT_SOONG_NAMESPACES += \
    $(LOCAL_PATH)

# Inherit from the proprietary files makefile.
$(call inherit-product, vendor/xiaomi/sm6375-common/sm6375-common-vendor.mk)
