# ecmc_plugin_daq

Data acquisition (DAQ) plugin for [ECMC](https://github.com/epics-modules/ecmc), configured through [ecmccfg](https://github.com/paulscherrerinstitute/ecmccfg).

The plugin collects registered ECMC data items, including motion values and EtherCAT scalars or oversampling arrays, in the same realtime cycle. It packages them as EPICS DOUBLE waveforms. Each waveform is a cycle snapshot, not a history of successive cycles. Hardware oversampling items can contain multiple samples within one snapshot.

## Configuration

An Array contains one or more Channels; each Channel contains one or more DataItems. Configure the ECMC data sources before adding them to the plugin. Create and finalize each array in order before IOC startup completes.

Replace the example module version with the installed version, and adapt axis IDs and EtherCAT paths to the actual configuration.

```iocsh
require ecmc_plugin_daq <installed-version> "PLUGIN_ID=0"

# Array containing motion data
epicsEnvSet(NAME,Motion)
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddArray.cmd "NAME=${NAME}"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddChannel.cmd "NAME=${NAME},TYPE=100,DESC=Motion setpoints"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd "NAME=${NAME},PARAM=ax1.setpos"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd "NAME=${NAME},PARAM=ax2.setpos"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQFinalizeArray.cmd "NAME=${NAME}"

# Independent array containing EtherCAT data
epicsEnvSet(NAME,Hardware)
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddArray.cmd "NAME=${NAME}"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddChannel.cmd "NAME=${NAME},TYPE=200"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQAddDataItem.cmd "NAME=${NAME},PARAM=ec0.s13.positionActual01"
${SCRIPTEXEC} ${ecmc_plugin_daq_DIR}ecmcDAQFinalizeArray.cmd "NAME=${NAME}"
```

| Configuration script | Parameters |
| --- | --- |
| ecmcDAQAddArray.cmd | NAME: array name, also used for the asyn port and PV names |
| ecmcDAQAddChannel.cmd | NAME: array name; TYPE: user-defined numeric channel identifier; DESC: optional description |
| ecmcDAQAddDataItem.cmd | NAME: array name; PARAM: registered ECMC data-item name; FORMAT and SEND_OLD: optional |
| ecmcDAQFinalizeArray.cmd | NAME: array name; DATA_FLNK: optional waveform forward link |

Channels are appended to the most recently created array; items are appended to its most recently created channel. Keep NAME consistent throughout each array configuration. Finalization connects the data sources and loads the waveform record with the calculated NELM.

### Data-item options

| FORMAT | Meaning |
| --- | --- |
| 0 (default) | Raw numeric value |
| 1 | Integer nanoseconds converted to a 32-bit microsecond counter |
| 2 | Same conversion minus one ECMC period; useful for aligning oversampling timestamps |
| 3 | Integer nanoseconds minus one ECMC period |

Time conversion is intended for integer timestamp sources. FORMAT=2 subtracts the period after masking to 32 bits, so consumers should account for rollover.

SEND_OLD=0 (default) uses fresh data. SEND_OLD=1 shifts the item stream by one element: for a scalar this means the preceding cycle, for an oversampling array it means a one-element shift.

## EPICS interface and acquisition control

Assuming an IOC prefix of `MYIOC:`:

| PV | Description |
| --- | --- |
| MYIOC:DAQ-Motion-DataAct | DOUBLE waveform, I/O Intr |
| MYIOC:DAQ-Motion-EnaCmd | Binary acquisition command: 1 = enabled, 0 = disabled |
| MYIOC:DAQ-Hardware-DataAct | Independent hardware waveform |
| MYIOC:DAQ-Hardware-EnaCmd | Independent acquisition command |

Asyn port: `ECMC.PLUGIN.DAQ.<NAME>`. Parameters: `plugin.daq.<NAME>.data` and `plugin.daq.<NAME>.enable`.

Acquisition is enabled by default, preserving the previous effective startup behavior. Each array can be stopped or started independently while the IOC continues running:

```sh
caput MYIOC:DAQ-Motion-EnaCmd 0
caget MYIOC:DAQ-Motion-DataAct
caput MYIOC:DAQ-Motion-EnaCmd 1
camonitor MYIOC:DAQ-Motion-DataAct
```

Disabling stops collection and waveform callbacks for that array; the last published frame remains available. Already queued callbacks may arrive briefly after the disable command. Re-enabling resumes new snapshots. Other arrays and motion control are unaffected.

The feature branch connects the asyn integer write to the actual acquisition state using an atomic flag. The realtime path checks this flag without adding a mutex and no longer republishes the enable parameter every cycle.

## Waveform format

![Data format](doc/dataformat.png)

All fields and payload values are stored as doubles. For N channels:

| Zero-based index | Meaning |
| --- | --- |
| 0 | Number of channels (N) |
| 1 | EtherCAT cycle time in microseconds, unsigned 32-bit counter |
| 2 + 4i | Channel type code (user-defined) |
| 3 + 4i | Zero-based payload start index |
| 4 + 4i | Number of payload elements |
| 5 + 4i | Reserved, currently -1 |

Here i ranges from 0 to N-1. Payload starts at index 2 + 4N. Items are concatenated in configuration order. Total waveform length is 2 + 4N plus the sum of the payload element counts.

For example, a two-channel snapshot with two scalar items in each channel:

```text
2 123456 100 10 2 -1 200 12 2 -1 1.25 2.50 1200 2400
```

Channel 100 contains values at indices 10 and 11; channel 200 contains values at indices 12 and 13.

The cycle timestamp wraps every 2^32 microseconds (approximately 71.6 minutes). For elapsed time, use unsigned modulo-2^32 subtraction. Compare embedded timestamps rather than EPICS record timestamps to match snapshots from different arrays.

## RT acquisition optimization

The RT optimization branch copies complete data items directly into the existing
waveform buffer. Raw items with SEND_OLD=0 use a conversion selected at
initialization; contiguous double items use a block copy. Timestamp formats,
SEND_OLD and unusual source layouts retain the original element conversion.
The waveform header, item ordering, timestamps, enable behavior and RT callback
location/rate are unchanged. No additional thread, queue or RT allocation is
introduced. Performance gains depend on payload composition and must be measured.

## Realtime and transport considerations

Data is sampled in the ECMC realtime thread. The EPICS/asyn waveform delivery path is separate from the acquisition instant; Channel Access clients can miss or coalesce updates, particularly at high cycle rates. A monitor is not a guaranteed lossless recording of every cycle. Match arrays using their embedded cycle timestamps, not callback arrival times.

The waveform record has an asyn FIFO configured for 1000 entries. This does not guarantee end-to-end lossless delivery. Large oversampling payloads and multiple active arrays increase processing and transport load; verify RT execution time and client throughput on the target IOC.

## Integration testing

The optional SIMSLIT regression suite in [ecmc_engineering](https://github.com/anderssandstrom/ecmc_engineering) covers waveform headers and data values, independent enable/disable, physical and virtual axis motion, and matching embedded cycle timestamps in open- and closed-loop simulation. The combined 24-test Safety/DAQ suite passed on the feature-branch integration setup.

```sh
./run_slit_tests.py --prebuilt --image ecmc-dev:local-plugins --daq --case daq --loop both
```

Use a matching prebuilt image containing the tested plugin revision. Absolute RT timing and physical oversampling hardware behavior need separate validation.

See [iocsh](iocsh/) for additional configuration examples.

### Shared cycle timestamp

The 32-bit microsecond header timestamp is sampled once at the start of each DAQ plugin invocation and reused for every enabled array in that invocation. The header layout, wraparound and synchronous RT waveform callbacks are unchanged. This is a plugin acquisition timestamp, not a hardware oversampling timestamp.
