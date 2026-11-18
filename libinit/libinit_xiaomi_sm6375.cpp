/*
   Copyright (c) 2015, The Linux Foundation. All rights reserved.
                 2016 The CyanogenMod Project.
                 2019-2020 The LineageOS Project.
                 2021 The Android Open Source Project.
                 2022-2024 The LineageOS Project.

   SPDX-License-Identifier: Apache-2.0

 */

#include <libinit_xiaomi_sm6375.h>

#include <unistd.h>

#include <android-base/file.h>
#include <android-base/properties.h>
#include <android-base/strings.h>

#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

#include "vendor_init.h"

using android::base::GetProperty;
using android::base::ReadFileToString;
using android::base::Split;
using android::base::Trim;
using std::string;

static const string source_partitions[] = {
    "", "bootimage.", "odm.", "product.", "system.",
    "system_dlkm.", "system_ext.", "vendor.", "vendor_dlkm."
};

static void property_override(const string& prop, const string& value) {
    auto pi = (prop_info*)__system_property_find(prop.c_str());

    if (pi != nullptr)
        __system_property_update(pi, value.c_str(), value.length());
    else
        __system_property_add(prop.c_str(), prop.length(), value.c_str(), value.length());
}

static void set_ro_product_prop(const string& prop, const string& value) {
    for (const string& source : source_partitions)
        property_override("ro.product." + source + prop, value);
}

// brand/name/device:release/id/incremental:type/tags -> name-type release id incremental tags
static string fingerprint_to_description(const string& fingerprint) {
    auto parts = Split(fingerprint, "/");
    if (parts.size() != 6) return "";
    auto device = Split(parts[2], ":");
    auto build = Split(parts[4], ":");
    if (device.size() != 2 || build.size() != 2) return "";

    return parts[1] + "-" + build[1] + " " + device[1] + " " + parts[3] + " " + build[0] + " " +
           parts[5];
}

static bool matches(const string& wanted, const string& actual) {
    return wanted.empty() || wanted == actual;
}

void vendor_load_properties() {
    string sku = GetProperty("ro.boot.product.hardware.sku", "");
    string board_id = GetProperty("ro.boot.board_id", "");
    string soc_id;
    ReadFileToString("/sys/devices/soc0/soc_id", &soc_id);
    soc_id = Trim(soc_id);

    for (const auto& v : variants) {
        if (!matches(v.sku, sku) || !matches(v.board_id, board_id) || !matches(v.soc_id, soc_id))
            continue;

        set_ro_product_prop("brand", v.brand);
        set_ro_product_prop("device", v.device);
        set_ro_product_prop("marketname", v.marketname);
        set_ro_product_prop("model", v.model);
        set_ro_product_prop("name", v.name);
        property_override("vendor.usb.product_string", v.marketname);

        if (access("/system/bin/recovery", F_OK) != 0) {
            property_override("bluetooth.device.default_name", v.marketname);
            // Only the global fingerprint: the partition ones key the package cache.
            property_override("ro.build.fingerprint", v.build_fingerprint);
            property_override("ro.bootimage.build.fingerprint", v.build_fingerprint);
            property_override("ro.build.description",
                              fingerprint_to_description(v.build_fingerprint));
        }
        return;
    }
}
