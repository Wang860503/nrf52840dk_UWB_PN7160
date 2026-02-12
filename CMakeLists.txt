#
# Copyright (c) 2018 Nordic Semiconductor
#
# SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
#
cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(NONE)

target_include_directories(app PRIVATE
    src
    src/inc/
    src/NfcLibrary_NCI2.0/inc
    src/NfcLibrary_NCI2.0/NxpNci20/inc
    src/NfcLibrary_NCI2.0/NdefLibrary/inc
    src/TML/inc
    src/nxp_logic/inc
    src/ext/firmware_images/SR1XX/
    src/ext/boards/nrf52840dk/bluetooth/profiles/private_profile/
    src/libs/halimpl/inc/
    src/libs/halimpl/fwd/
    src/libs/halimpl/transport/SPI/
    src/libs/uci-core/inc/
    src/libs/uci-core/inc/SR1XX/
    src/libs/uwb-iot/uwb_core/include/
    src/libs/uwb-iot/uwb_api/Api/
    src/libs/uwb-iot/uwb_api/Api/SR1xx/
    src/libs/uwb-iot/uwb_api/Api/SR1xx/SR150/
    src/libs/halimpl/fwd/SR1XX/
    src/boards/Host/Rhodes4/
    src/boards/Rhodes4_SPI/
    src/se_mw/se_hostlib/hostLib/fira/inc/
    src/se_mw/se_hostlib/hostLib/inc/
    src/se_mw/se_hostlib/hostLib/libCommon/infra/
    src/se_mw/sss/inc/
    src/se_mw/sss/port/default/
    src/demos/common/
    src/firmware_images/SR1XX/Prod_ROW/
    src/firmware_images/SR1XX/
    src/pwm/
)

target_compile_definitions(app PRIVATE 
    RW_SUPPORT      
)

# NORDIC SDK APP START
file(GLOB_RECURSE app_sources "src/*.c")
target_sources(app PRIVATE
  ${app_sources}
)

# NORDIC SDK APP END
