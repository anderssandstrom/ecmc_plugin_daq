include /ioc/tools/driver.makefile

MODULE = ecmc_plugin_daq

BUILDCLASSES = Linux
ARCH_FILTER = deb10%

# Run 7.0.6 for now
EXCLUDE_VERSIONS+=3 7.0.5 7.0.6

IGNORE_MODULES += asynMotor
IGNORE_MODULES += motorBase

USR_CXXFLAGS += -std=c++17
OPT_CXXFLAGS_YES = -O3

# dependencies
#ECmasterECMC_VERSION = v1.1.0
ecmc_VERSION = 9.1.0

BASE_DIR = .
SRC_DIR = $(BASE_DIR)/src
DB_DIR =  $(BASE_DIR)/Db
SCRIPTS_DIR = $(BASE_DIR)/scripts
DB_DIR =  $(BASE_DIR)/Db
SOURCES += $(SRC_DIR)/ecmcDAQDataArray.cpp
SOURCES += $(SRC_DIR)/ecmcDAQDataChannel.cpp
SOURCES += $(SRC_DIR)/ecmcDAQWrap.cpp
SOURCES += $(SRC_DIR)/ecmcPluginDAQ.c
DBDS += $(SRC_DIR)/ecmcDAQPlg.dbd
TEMPLATES += $(wildcard $(DB_DIR)/*.template)
SCRIPTS += ./startup.cmd
SCRIPTS += $(SCRIPTS_DIR)/ecmcAddDaqArray.cmd
SCRIPTS += $(SCRIPTS_DIR)/ecmcAddDaqChannel.cmd
SCRIPTS += $(SCRIPTS_DIR)/ecmcAddDaqDataItem.cmd
SCRIPTS += $(SCRIPTS_DIR)/ecmcLoadDaqArrayRecords.cmd
