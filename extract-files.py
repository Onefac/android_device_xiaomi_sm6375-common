#!/usr/bin/env -S PYTHONPATH=../../../tools/extract-utils python3
#
# SPDX-FileCopyrightText: 2024 The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

import extract_utils.tools
from extract_utils.fixups_blob import (
    blob_fixup,
    blob_fixups_user_type,
)
from extract_utils.fixups_lib import (
    lib_fixup_remove,
    lib_fixups,
    lib_fixups_user_type,
)
from extract_utils.main import (
    ExtractUtils,
    ExtractUtilsModule,
)

namespace_imports = [
    'device/xiaomi/sm6375-common',
    'hardware/qcom-caf/wlan',
    'hardware/qcom-caf/blair',
    'hardware/xiaomi',
    'vendor/qcom/opensource/commonsys/display',
    'vendor/qcom/opensource/commonsys-intf/display',
    'vendor/qcom/opensource/dataservices',
]

def lib_fixup_vendor_suffix(lib: str, partition: str, *args, **kwargs):
    return f'{lib}-{partition}' if partition == 'vendor' else None

lib_fixups: lib_fixups_user_type = {
    **lib_fixups,
    (
        'vendor.qti.diaghal@1.0',
        'vendor.qti.imsrtpservice@3.0',
        'vendor.qti.imsrtpservice@3.1',
        'vendor.qti.ImsRtpService-V1-ndk'
    ): lib_fixup_vendor_suffix,
    (
        'android.hardware.graphics.allocator-V1-ndk',
        'android.hardware.graphics.composer3-V2-ndk',
        'libmilut',
        'libmips',
        'libmisr',
        'libagmmixer',
        'vendor.qti.hardware.display.composer3-V1-ndk',
    ): lib_fixup_remove,
}

blob_fixups: blob_fixups_user_type = {
    'system/framework/WfdCommon.jar': blob_fixup()
        .apktool_patch('blob-patches/WfdCommon.patch'),
    'system_ext/lib64/libwfdservice.so': blob_fixup()
        .replace_needed('android.media.audio.common.types-V4-cpp.so', 'android.media.audio.common.types-V5-cpp.so'),
    (
        'vendor/etc/media_codecs.xml',
        'vendor/etc/media_codecs_blair.xml',
    ): blob_fixup()
        .regex_replace('.*media_codecs_(c2_audio|google_audio|google_c2|google_telephony|google_video|vendor_audio).*\n', ''),
    'vendor/etc/perf/perfconfigstore.xml': blob_fixup()
        .regex_replace(r'(Name="vendor\.debug\.enable\.memperfd"\s+Value=")true"', r'\1false"')
        .regex_replace(r'(Name="ro\.vendor\.perf\.ss(v2)?"\s+Value=")true"', r'\1false"'),
    'vendor/lib64/vendor.libdpmframework.so': blob_fixup()
        .add_needed('libhidlbase_shim.so')
        .add_needed('libbinder_shim.so'),
    (
        'vendor/lib64/libqcc_sdk.so', 
        'vendor/lib64/libqms_client.so',
        'vendor/bin/qcc-vendor',
        'vendor/bin/xtra-daemon',
        'vendor/bin/qms',
        'vendor/bin/cnd',
    ): blob_fixup()
        .add_needed('libbinder_shim.so'),
    (
        'vendor/lib64/libdlbdsservice.so',
        'vendor/lib64/libdlbpreg.so',
        'vendor/lib64/soundfx/libdlbvol.so',
        'vendor/lib64/soundfx/libhwdap.so',
    ): blob_fixup()
        .add_needed('libstagefright_foundation-v33.so'),
    'vendor/lib64/libqcodec2_core.so': blob_fixup()
        .add_needed('libcodec2_shim.so'),
    (
        'vendor/bin/hw/vendor.dolby.media.c2@1.0-service',
        'vendor/bin/hw/vendor.qti.media.c2@1.0-service',
    ): blob_fixup()
        .binary_regex_replace(bytes.fromhex('00218052'), bytes.fromhex('00248052')),
    (
        'vendor/lib64/libdpps.so',
        'vendor/lib64/libsnapdragoncolor-manager.so',
        'odm/lib64/hw/displayfeature.default.so',
    ): blob_fixup()
        .replace_needed('libtinyxml2.so', 'libtinyxml2-v34.so'),
    'vendor/etc/seccomp_policy/atfwd@2.0.policy': blob_fixup()
        .add_line_if_missing('lseek: 1'),
    (
        'vendor/lib64/libdisplaydebug.so',
    ): blob_fixup()
        .replace_needed('android.hardware.graphics.composer3-V2-ndk.so', 'android.hardware.graphics.composer3-V3-ndk.so'),
    'vendor/lib64/libxiaomi_qcril.so': blob_fixup()
        .binary_regex_replace(
            bytes.fromhex('c100805272ae01941f1c007280060054'),
            bytes.fromhex('c100805272ae01941f1c00721f2003d5'),
        ),
    'vendor/etc/init/hw/init.qcom.rc': blob_fixup()
        .regex_replace(r'.*keep_debugfs_mounted.*\n', ''),
    'vendor/etc/init/hw/init.qti.kernel.rc': blob_fixup()
        .regex_replace(r'.*(cvp/cvp/boot|start memory-\w+-boot).*\n', '')
        .regex_replace(r'\nservice memory-\w+-boot .*\n(    .*\n)*', ''),
    'system_ext/etc/init/qspa_system.rc': blob_fixup()
        .regex_replace(r'\$\{ro\.boot\.vendor\.qspa:-default\}', 'default'),
}  # fmt: skip

module = ExtractUtilsModule(
    'sm6375-common',
    'xiaomi',
    blob_fixups=blob_fixups,
    lib_fixups=lib_fixups,
    namespace_imports=namespace_imports,
    check_elf=True,
)

if __name__ == '__main__':
    utils = ExtractUtils.device(module)
    utils.run()