
#==============================================================================
# ecmcAddDaqArray.cmd
#-------------- Information:
#- Description: ecmc_plugin_daq ecmcAddDaqArray.cmd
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
#################################################################################

#-               Name  , Asyn port name
ecmcAddDAQArray(${NAME},ECMC.PLUGIN.DAQ.${NAME})

