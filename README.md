ecmc_plugin_daq
======

A shared library with DAQ (data acquisition) functionalities loadable into ecmc:

https://github.com/epics-modules/ecmc (or local ess fork https://github.com/icshwi/ecmc).

Configuration is made through ecmccfg:

https://github.com/paulscherrerinstitute/ecmccfg (ot local ess fork https://github.com/icshwi/ecmccfg)

# Introduction
The plugin can package ecmc data into arrays of double (collected in the same realtime loop). Data can be both ethercat data (also supports oversampling) or from other objects in ecmc, like motion. The advantage of this is that all data is sampled at the same time.

The structure of the data can be divided into 3 levels of objects:
* Array
* Channel
* DataItem
The Array is the top level object that represents the final array, the plugin supports multiple array objects. Each Array object can contain several Channels and each Channel can contain several DataItems.

The first elements in the Array contains header data describing the contets of the array.
![dataformat.png](doc/dataformat.png)

To summarize:
1. First element of array is always the channel count
2. Second element is the ethercat time (micro seconds, 32bit)
3. Each channel then have a 4 element header:

    1. Type code (defined by user)
    2. Data start position in array
    3. Data element count in array
    4. Spare for future use

## Loading of DAQ plugin in ecmc: 

The plugin should be loaded in ecmc by use of require, the parameter PLUGIN_ID needs to be defined:
```
require ecmc_plugin_daq sandst_a "PLUGIN_ID=0"
```

## Defining the array:

Create an empty array object with ecmcDAQAddArray.cmd:
```
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddArray.cmd,         "NAME=TestArray01"
```
This will an empty array object named "TestArray01"

This "NAME" parameter is also used to define the asyn port name and the asyn parameter name for for accessing the waveform data.

### Adding a channel in the array

Add a channel to the last created array with ecmcDAQAddChannel.cmd. The parameter TYPE needs to be defined in the function call:
* TYPE : User defined number for identification of the data channelm type. The type can for instance be used by a consumer of data to trigger different analysis for differet types.

Example:
```
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddChannel.cmd,      "TYPE=1234"
```

### Adding a data item the a channel

Add a channel to the last created array with ecmcDAQAddDataItem.cmd. The command takes two parameters:
1. PARAM  : Parameter name to specify the data to read from ecmc, ec0.s1.analogInput01, ax1.poserr,...
2. FORMAT : Optional formatting of data:
```
       0 = raw (default)             : Take raw value (do not apply special format)
       1 = time_micro_s              : Time: Recalc 64bit nano seconds to 32 bit micro second counter
       2 = time_micro_s_minus_period : Time: Recalc 64bit nano seconds to 32 bit micro second counter minus one ec-period.
                                       Useful for oversampling slaves where normally the nextsync time is available.
                                       The calculated time then would correspond to the first data in the array recived.
       3 = time_ns_minus_period      : Time: Raw value minus one period.
```
### Finalizing a array
When the configurations for an array is finalized then the ecmcDAQFinalizeArray.cmd must be called.
The command will read the total array size (header plus data) from the plugin and then load the database with the waveform record (with correct NELM). The command takes the array name as a parameter ("NAME").

The wawform record will be named:
"${PREFIX}:DAQ-${NAME}-DataAct"

Example:
```
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQFinalizeArray.cmd,     "NAME=TestArray01"
```

## Example:

The below example configures 2 array objects:
1. Array "Testing1" containg 3 channels with a few data items (also arrays from oversampling slaves)
2. Array "Testing2" containg 2 channels with a few data items

```
##############################################################################
## Load daq plugin
#
require ecmc_plugin_daq sandst_a "PLUGIN_ID=0"

epicsEnvSet(NAME,Testing1)
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddArray.cmd,        "NAME=${NAME}"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddChannel.cmd,      "TYPE=1234"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.ONE,FORMAT=2"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.positionActual01"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ax1.setpos"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.positionActual01"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddChannel.cmd,      "TYPE=4321"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.ONE,FORMAT=2"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.positionActual01"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ax1.setpos"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddChannel.cmd,      "TYPE=3702"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s9.mm.analogInputArray01"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s9.mm.analogInputArray02"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQFinalizeArray.cmd    "NAME=${NAME}"

epicsEnvSet(NAME,Testing2)
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddArray.cmd,        "NAME=${NAME}"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddChannel.cmd,      "TYPE=1234"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.ONE,FORMAT=2"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.positionActual01"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ax1.setpos"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.positionActual01"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddChannel.cmd,      "TYPE=4321"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.ONE,FORMAT=2"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ec0.s13.positionActual01"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd,     "PARAM=ax1.setpos"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQFinalizeArray.cmd    "NAME=${NAME}"

```

Records:
```
c6025a> dbgrep *DAQ*
c6025a:DAQ-Testing1-Enable
c6025a:DAQ-Testing2-Enable
c6025a:DAQ-Testing1-DataAct
c6025a:DAQ-Testing2-DataAct
```

Array data "Testing1":
```
caget -t c6025a:DAQ-Testing1-DataAct
14:22:04.745986 c6025a:DAQ-Testing1-Data-Act 3 2134284536 1234 14 6 -1 4321 20 5 -1 3702 25 200 -1 4293967 0 0 0 0 0 4293967 0 0 0 0 -5 -8 -7 -5 -5 -5 -7 -5 -7 -5 -7 -7 -5 -7 -7 -3 -5 -5 -9 -4 -5 -5 -9 -5 -8 -8 -7 -7 -7 -8 -5 -4 -8 -8 -7 -5 -7 -4 -5 -9 -8 -8 -11 -7 -4 -5 -8 -8 -8 -9 -5 -7 -4 -4 -5 -9 -7 -4 -10 -7 -7 -8 -8 -5 -5 -7 -8 -8 -5 -5 -8 -7 -7 -7 -8 -8 -7 -4 -7 -8 -8 -7 -8 -7 -5 -9 -8 -7 -8 -9 -9 -5 -7 -7 -8 -5 -9 -8 -9 -5 -5 -3 -5 -4 -6 -4 -6 -5 -5 -5 -6 -6 -4 -5 -4 -6 -6 -6 -5 -6 -4 -4 -5 -6 -7 -7 -6 -4 -7 -4 -6 -6 -8 -6 -5 -4 -4 -5 -4 -6 -6 -6 -6 -5 -4 -6 -3 -4 -7 -9 -6 -4 -3 -4 -6 -6 -5 -5 -7 -5 -5 -4 -6 -5 -3 -6 -6 -6 -5 -4 -4 -5 -3 -4 -5 -5 -6 -5 -5 -6 -6 -5 -4 -7 -3 -6 -6 -5 -6 -6 -5 -5 -3 -4 -6 -6 -5 -7 -6 -5 

In this case the header is "3 2134284536 1234 14 6 -1 4321 20 5 -1 3702 25 200 -1":
0.  Channel count                          : 3
1.  EtherCAT dc time in micro seconds      : 2134284536
2.  Type of first channel                  : 1234
3.  Data starts at element                 : 14
4.  Data element count                     : 6
5.  Spare                                  : -1
6.  Type of second channel                 : 4321
7.  Data starts at element                 : 20
8.  Data element count                     : 5
9.  Spare                                  : -1
10. Type of third channel                  : 3702
11. Data starts at element                 : 25
12. Data element count                     : 200  (two oversampling arrays of size 100)
13. Spare                                  : -1
14. First data element of first ch. "1234" : 4293967
15. Second data element of first ch.       : 0
...
...
25. Data start element for third ch.       : -5
...
...
```

Array data "Testing2":
```
caget -t c6025a:DAQ-Testing2-DataAct
14:21:22.652988 c6025a:DAQ-Testing2-Data-Act 2 2092191543 1234 10 6 -1 4321 16 5 -1 4293967 0 0 0 0 0 4293967 0 0 0 0 
```