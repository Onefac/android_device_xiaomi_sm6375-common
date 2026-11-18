/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <string>
#include <vector>

// Empty selector fields match anything.
struct variant_info {
    std::string sku;       // ro.boot.product.hardware.sku
    std::string board_id;  // ro.boot.board_id
    std::string soc_id;    // /sys/devices/soc0/soc_id

    std::string brand;
    std::string device;
    std::string marketname;
    std::string model;
    std::string name;
    std::string build_fingerprint;
};

// Defined by the device, first match wins.
extern const std::vector<variant_info> variants;
