#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include "specs_led/led_client.h"
#include "specs_wifi/wpa_supplicant.h"
#include "specs_bluez/DbusBluez.h"

// codegen
//  gdbus-codegen --c-namespace WIFI --interface-prefix fi.w1.wpa_supplicant1 --c-generate-autocleanup all --generate-c-code wpa_supplicant wpa_supplicant.xml
//  gdbus-codegen --c-namespace RDKC --interface-prefix control.light.LedIf --c-generate-autocleanup all --generate-c-code led_client DBusLedMgr.xml
// gdbus-codegen --c-namespace bluez --c-generate-autocleanup all --generate-c-code DbusBluez --c-generate-object-manager DbusBluez.xml

#include <stdbool.h>
#include <stdio.h>

#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MULTICAST_PORT 9092
#define MULTICAST_GROUP "224.0.55.55"

#define BLUEZ_INTERFACE "org.bluez"

// Utility functions
// const char *DefaultStringWhenNull(const char *str, const char *default_str_value)
// {
//     return (str != NULL) ? str : default_str_value;
// }
// const char *StringOrNullMarker(const char *str)
// {
//     return DefaultStringWhenNull(str, "(null)");
// }

static void wifi_interface_properties_changed_cb(GDBusProxy *proxy, GVariant *changed_properties,
                                                GStrv invalidated_properties, gpointer user_data);

static void bluez_interface_properties_changed_cb(GDBusObjectManagerClient *aManager, 
                                            GDBusObjectProxy *aObject, GDBusProxy *aInterface, 
                                            GVariant *aChangedProperties, 
                                            const gchar *const *aInvalidatedProps, gpointer apClosure);

g_autoptr(RDKCLed) led = NULL;
void* MonitorEvents(void *arg);

int main()
{
    // Client - ledmgr
    g_autoptr(GError) err = NULL;

    g_autoptr(GDBusConnection) bus_session = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, &err);
    if (!bus_session) {
        printf("g_bus_get_sync:%s\n", err->message);
        return 1;
    }

    led = rdkc_led_proxy_new_sync(bus_session, G_DBUS_PROXY_FLAGS_NONE,
            "control.light.LedManager", "/control/light/LedManagerObject", NULL, &err);
    if (!led) {
        printf("rdkc_led_proxy_new_sync:%s\n", err->message);
        return 1;
    }

    g_autoptr(GString) interface_object_path = NULL;

    g_autoptr(GDBusConnection) bus_system = g_bus_get_sync(G_BUS_TYPE_SYSTEM, NULL, &err);
    if (!bus_system) {
        printf("g_bus_get_sync:%s\n", err->message);
        return 1;
    }

    // wpa_supplicant doesn't use the ObjectManager. Instead, it has a static object called
    // the "Supplicant" at a well-known location. From there you can enumerate the list
    // of interfaces.
    g_autoptr(WIFISupplicant) supplicant = wifi_supplicant_proxy_new_sync(bus_system, G_DBUS_PROXY_FLAGS_NONE,
                                        "fi.w1.wpa_supplicant1", "/fi/w1/wpa_supplicant1", NULL, &err);
    if (!supplicant) {
        printf("wifi_supplicant_proxy_new_sync:%s\n", err->message);
        return 1;
    }

    // the syntax is a little complex, but this is basically a list of c strings
    // These are the interfaces that wpa_supplicant is managing. it'll return a list
    // of dbus object paths
    const gchar *const *interface_list = wifi_supplicant_get_interfaces(supplicant);
    if (interface_list) {
        for (const gchar *const *iter = interface_list; *iter; iter++) {
            interface_object_path = g_string_new(*iter);
            break;
        }
    }

    printf("%s:%d iface:%s\n", __FUNCTION__, __LINE__, interface_object_path->str);

    g_autoptr(WIFIInterface) wifi_interface = wifi_interface_proxy_new_sync(bus_system, G_DBUS_PROXY_FLAGS_NONE,
        "fi.w1.wpa_supplicant1", interface_object_path->str, NULL, &err);
    if (!wifi_interface) {
        printf("wifi_interface_proxy_new_sync:%s\n", err->message);
        return 1;
    }

    printf("%s:%d state:%s\n", __FUNCTION__, __LINE__, wifi_interface_get_state(wifi_interface));

    g_signal_connect(wifi_interface, "g-properties-changed",
                        G_CALLBACK(wifi_interface_properties_changed_cb), NULL);

    GDBusObjectManager *manager;
    manager = g_dbus_object_manager_client_new_sync(
                bus_system, G_DBUS_OBJECT_MANAGER_CLIENT_FLAGS_NONE, BLUEZ_INTERFACE, "/", bluez_object_manager_client_get_proxy_type,
                NULL /* unused user data in the Proxy Type Func */, NULL /*destroy notify */, NULL /* cancellable */, &err);
    g_signal_connect(manager, "interface-proxy-properties-changed", 
                        G_CALLBACK(bluez_interface_properties_changed_cb), NULL);

    pthread_t thread_id;
    if (!pthread_create(&thread_id, NULL, MonitorEvents, NULL))
    {
        printf("Created thread to listen to events: %d", thread_id);
    }
    printf("\nAfter Thread\n");

    g_autoptr(GMainLoop) main_loop = g_main_loop_new(NULL, FALSE);
    g_main_loop_run(main_loop);

    return 0;
}

void wifi_interface_properties_changed_cb(
  GDBusProxy    *proxy,
  GVariant      *changed_properties,
  GStrv          invalidated_properties G_GNUC_UNUSED,
  gpointer       user_data G_GNUC_UNUSED)
{
    if (!led) {
        printf("Error: Cannot set LED params\n");
    }

    const gchar *key;
    GVariant *value;

    GVariantIter iter;
    g_variant_iter_init(&iter, changed_properties);

    g_autoptr(GError) err = NULL;
    static bool isBlinking = false;

    // @see specs_wifi/wpa_supplicant.xml for list of possible properties
    // look at f1.w1.wpa_supplicant.Interface <property> </property>
    while (g_variant_iter_next(&iter, "{&sv}", &key, &value)) {

        gchar * value_str;
        value_str = g_variant_print(value, TRUE);

        if (g_strcmp0(key, "State") == 0) {
            if ((g_strcmp0(value_str, "\'associated\'") == 0) || (g_strcmp0(value_str, "\'completed\'") == 0))
            {
                printf("%s:%d State: associated isBlinking = %d\n", __FUNCTION__, __LINE__, isBlinking);
                if(false == isBlinking) {
                    system("audioutil /etc/Ding_Ding.wav 100 &");
                    rdkc_led_call_set_led_parameters(led, "WHITE", "DOUBLE_BLINK", NULL, NULL, &err);
                    sleep(2);
                    rdkc_led_call_set_off_sync(led, NULL, NULL, &err);
                    isBlinking = true;
                }
            }
            else if (g_strcmp0(value_str, "\'disconnected\'") == 0)
            {
                printf("%s:%d State: Now disconnected isBlinking = %d, will set off if true\n", __FUNCTION__, __LINE__, isBlinking);
                rdkc_led_call_set_led_parameters(led, "AMBER", "BLINK", NULL, NULL, &err);
                isBlinking = false;
            }
        }

        if(NULL != err && NULL != err->message) {
            printf("Error : %s\n", err->message);
        }
    }
}

/* Thread handler for Door bell button press and Event notification */
void* MonitorEvents(void* args)
{
   struct sockaddr_in addr;
   int addrlen, sock, cnt;
   struct ip_mreq mreq;
   char message[512];

   /* set up socket */
   sock = socket(AF_INET, SOCK_DGRAM, 0);
   if (sock < 0) {
     perror("socket");
     exit(1);
   }

   bzero((char *)&addr, sizeof(addr));
   addr.sin_family = AF_INET;
   addr.sin_addr.s_addr = htonl(INADDR_ANY);
   addr.sin_port = htons(MULTICAST_PORT);
   addrlen = sizeof(addr);

    /* receives multicast packets */
    if (bind(sock, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }
    mreq.imr_multiaddr.s_addr = inet_addr(MULTICAST_GROUP);
    mreq.imr_interface.s_addr = htonl(INADDR_ANY);

    if (setsockopt(sock, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
        perror("setsockopt mreq");
        exit(1);
    }

    g_autoptr(GError) err = NULL;
    while (1) {
        cnt = recvfrom(sock, message, sizeof(message), 0,(struct sockaddr *) &addr, &addrlen);
        if (cnt < 0) {
            perror("recvfrom");
            exit(1);
        }
        else if (cnt == 0) {
            break;
        }
        printf("%s: message = \"%s\"\n", inet_ntoa(addr.sin_addr), message);

        if(NULL != message) {
            if (strstr(message, "button-pressed")) {
                system("audioutil /etc/Ding_Ding.wav 100 &");
                rdkc_led_call_set_led_parameters(led, "WHITE", "DOUBLE_BLINK", NULL, NULL, &err);
            }
            else {
                rdkc_led_call_set_off_sync(led, NULL, NULL, &err);
            }
        }

        if(NULL != err && NULL != err->message) {
            printf("Error : %s\n", err->message);
        }
    }
}

void bluez_interface_properties_changed_cb(GDBusObjectManagerClient *aManager, GDBusObjectProxy *aObject, GDBusProxy *aInterface, GVariant *aChangedProperties, const gchar *const *aInvalidatedProps, gpointer apClosure)
{
    if (g_variant_n_children(aChangedProperties) > 0) {
        g_autoptr(GError) err = NULL;
        GVariantIter *iter;
        const gchar *key;
        GVariant *value;

        g_variant_get(aChangedProperties, "a{sv}", &iter);

        while (g_variant_iter_loop(iter, "{&sv}", &key, &value)) {
            gchar *value_str;

            value_str = g_variant_print(value, TRUE);
            if (value_str != NULL && g_strcmp0(key, "ActiveInstances") == 0) {
                printf("bluez_interface_properties_changed_cb key: %s value: %s\n", key, value_str);

                if (strstr(value_str, "byte 0x00")) {
                    rdkc_led_call_set_off_sync(led, NULL, NULL, &err);
                }
                else {
                    rdkc_led_call_set_led_parameters(led, "WHITE", "BLINK", NULL, NULL, &err);
                }
            }
        }
    }
}