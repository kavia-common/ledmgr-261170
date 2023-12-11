#include <gio/gio.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#ifdef G_OS_UNIX
#include <gio/gunixfdlist.h>
/* For STDOUT_FILENO */
#include <unistd.h>
#endif
#include "ledmgr.h"
#include "ledmgrlogger.h"

logDest logdestination=logDest_Rdk;
logLevel loglevelspecify=logLevel_Debug;

static void logLevelFromString(char const* s);
static void logDestinationFromString(char const* s);

static void logLevelFromString(char const* s)
{
    if(strcmp(s, "CRITICAL") == 0)
        loglevelspecify = logLevel_Critical;
    if(strcmp(s, "ERROR") == 0)
        loglevelspecify = logLevel_Error;
    if(strcmp(s, "WARNING") == 0)
        loglevelspecify = logLevel_Warning;
    if(strcmp(s, "INFO") == 0)
        loglevelspecify = logLevel_Info;
    if(strcmp(s, "DEBUG") == 0)
        loglevelspecify = logLevel_Debug;
    setLevel(loglevelspecify);
}

static void logDestinationFromString(char const* s)
{
    if (strcmp(s, "RDKLOG") == 0)
        logdestination = logDest_Rdk;
    if (strcmp(s, "STDOUT") == 0 || strcmp(s, "-") == 0)
        logdestination = logDest_Stdout;
    setDestination(logdestination);
}


static GDBusNodeInfo *introspection_data = NULL;

//Static Function declarations
static ledMgrOp_t ledOperationFromString(char const* s);
static ledMgrColor_t ledColorFromString(char const* s);

static ledMgrOp_t ledOperationFromString(char const* s)
{
    if(strcmp(s, "SOLID_LIGHT") == 0)
        return LED_MGR_OP_SOLID_LIGHT;
    if(strcmp(s, "SLOW_BLINK") == 0)
        return LED_MGR_OP_SLOW_BLINK;
    if(strcmp(s, "BLINK") == 0)
        return LED_MGR_OP_BLINK;
    if(strcmp(s, "DOUBLE_BLINK") == 0)
        return LED_MGR_OP_DOUBLE_BLINK;
    if(strcmp(s, "FAST_BLINK") == 0)
        return LED_MGR_OP_FAST_BLINK;
    if(strcmp(s, "NO_LIGHT") == 0)
        return LED_MGR_OP_NO_LIGHT;

    return LED_MGR_OP_MAX;
}

static ledMgrColor_t ledColorFromString(char const* s)
{
    if(strcmp(s, "WHITE") == 0)
        return LED_MGR_COLOR_WHITE;
    if(strcmp(s, "BLUE") == 0)
        return LED_MGR_COLOR_BLUE;
    if(strcmp(s, "AMBER") == 0)
        return LED_MGR_COLOR_AMBER;
    if(strcmp(s, "GREEN") == 0)
        return LED_MGR_COLOR_GREEN;
    if(strcmp(s, "RED") == 0)
        return LED_MGR_COLOR_RED;

    return LED_MGR_COLOR_MAX;
}

/* Introspection data: XML string describing the interfaces, methods */
static const gchar led_introspection_xml[] =
    "<node>"
    "  <interface name='control.light.LedIf'>"
    "    <method name='setOff'>"
    "      <arg direction='out' type='s' />"
    "    </method>"
    "    <method name='setLedParameters'>"
    "      <arg direction='in'  type='s' name='ledcolor' />"
    "      <arg direction='in'  type='s' name='optype' />"
    "      <arg direction='out' type='s' />"
    "    </method>"
    "  </interface>"
    "</node>";

static void handle_ledop_method_call (GDBusConnection       *connection,
                                        const gchar           *sender,
                                        const gchar           *object_path,
                                        const gchar           *interface_name,
                                        const gchar           *method_name,
                                        GVariant              *parameters,
                                        GDBusMethodInvocation *invocation,
                                        gpointer               user_data)
{
    if (g_strcmp0 (method_name, "setOff") == 0)
    {
        // Handle Led rest operation
        ledId_t id = LED_ID_CAMERA_FRONT_PANEL;
        int err = ledmgr_setOp(id, LED_MGR_OP_NO_LIGHT, LED_MGR_COLOR_WHITE);
        if((ledMgrErr_t)err == LED_MGR_ERR_NONE) {
            LEDMGR_LOG_INFO("Led off : Successful\n");
            g_dbus_method_invocation_return_value (invocation, g_variant_new ("(s)", "success"));
        }
        else {
            LEDMGR_LOG_ERROR("Led off : Failed\n");
            g_dbus_method_invocation_return_value (invocation, g_variant_new ("(s)", "fail"));
        }
    }
    else if (g_strcmp0 (method_name, "setLedParameters") == 0)
    {
        const gchar *ledcolor, *optype;
        g_variant_get (parameters, "(&s&s)", &ledcolor, &optype);

        ledMgrOp_t op = LED_MGR_OP_MAX;
        ledMgrColor_t color = LED_MGR_COLOR_MAX;
        ledId_t id = LED_ID_CAMERA_FRONT_PANEL;
        int err = LED_MGR_ERR_UNKNOWN;

        color = ledColorFromString(ledcolor);
        op = ledOperationFromString(optype);
        if (op != LED_MGR_OP_MAX && color != LED_MGR_COLOR_MAX) {
            err = ledmgr_setOp(id, op, color);
        }
        if((ledMgrErr_t)err == LED_MGR_ERR_NONE) {
            LEDMGR_LOG_INFO("Set led param: Successful\n");
            g_dbus_method_invocation_return_value (invocation, g_variant_new ("(s)", "success"));
        }
        else {
            LEDMGR_LOG_ERROR("Set led param: Failed\n");
            g_dbus_method_invocation_return_value (invocation, g_variant_new ("(s)", "fail"));
        }
    }
}

static const GDBusInterfaceVTable led_iface_vtable = { handle_ledop_method_call, NULL, NULL, { 0 } };

static void handler_on_bus_acquired (GDBusConnection *connection,
                                        const gchar     *name,
                                        gpointer         user_data)
{
    guint registration_id;
    LEDMGR_LOG_INFO("handler_on_bus_acquired\n");
    registration_id = g_dbus_connection_register_object (connection,
                                                        "/control/light/LedManagerObject",
                                                        introspection_data->interfaces[0],
                                                        &led_iface_vtable,
                                                        NULL,  /* user_data */
                                                        NULL,  /* user_data_free_func */
                                                        NULL); /* GError** */
    g_assert (registration_id > 0);
}

static void handler_on_name_acquired (GDBusConnection *connection,
                        const gchar     *name,
                        gpointer         user_data)
{
    LEDMGR_LOG_INFO("handler_on_name_acquired\n");
}

static void handler_on_name_lost (GDBusConnection *connection,
                            const gchar     *name,
                            gpointer         user_data)
{
    LEDMGR_LOG_ERROR("handler_on_name_lost, Exiting...\n");
    exit (1);
}

int main ()
{
    guint id;
    GMainLoop *loop;

    introspection_data = g_dbus_node_info_new_for_xml (led_introspection_xml, NULL);
    g_assert (introspection_data != NULL);

    LEDMGR_LOG_DEBUG("Start ledmgrmain\n");
    ledmgr_init();

    id = g_bus_own_name (G_BUS_TYPE_SESSION,
                                "control.light.LedManager",
                                G_BUS_NAME_OWNER_FLAGS_NONE,
                                handler_on_bus_acquired,
                                handler_on_name_acquired,
                                handler_on_name_lost,
                                NULL,
                                NULL);

    loop = g_main_loop_new (NULL, FALSE);
    g_main_loop_run (loop);
    g_bus_unown_name (id);
    g_dbus_node_info_unref (introspection_data);

    return 0;
}

