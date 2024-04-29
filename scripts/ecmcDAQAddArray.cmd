
#==============================================================================
# ecmcDAQAddArray.cmd
#-------------- Information:
#- Description: ecmc_plugin_daq ecmcDAQAddArray.cmd
#-              Add a DAQ-Array object
#-
#- by Anders Sandström, Paul Scherrer Institute, 2024
#- email: anders.sandstroem@psi.ch
#-
#-###############################################################################
#-
#- Arguments
#- NAME : Name of DAQ array object
#-
#-################################################################################

#-               Name  , Asyn port name
ecmcDAQAddArray(${NAME},ECMC.PLUGIN.DAQ.${NAME})
epicsEnvSet(ECMC_DAQ_CURR_CH,-1)
