#!/bin/bash

#Init
if [ -e "/var/run/dbus/session.address" ];then
    DBUS_SESSION_BUS_ADDRESS=`cat /var/run/dbus/session.address`
fi

function setLedParameters()
{
    # Read input for color and operation
    echo "Enter Led color (WHITE, BLUE, AMBER, GREEN, RED) : "
    read led_color
    echo "Enter Led operation"
    echo "  (SOLID_LIGHT, SLOW_BLINK, BLINK, DOUBLE_BLINK, FAST_BLINK, NO_LIGHT) : "
    read led_operation

    DBUS_SESSION_BUS_ADDRESS=${DBUS_SESSION_BUS_ADDRESS} dbus-send --session --print-reply --dest=control.light.LedManager /control/light/LedManagerObject control.light.LedIf.setLedParameters string:$led_color string:$led_operation
}

function setOff()
{
    DBUS_SESSION_BUS_ADDRESS=${DBUS_SESSION_BUS_ADDRESS} dbus-send --session --print-reply --dest=control.light.LedManager /control/light/LedManagerObject control.light.LedIf.setOff
}

# Main
echo "Enter 1 for setting LED parameters or any key to turn-off LED :"
read option

if [ ${option} == 1 ] ; then
    setLedParameters
else
    setOff
fi
