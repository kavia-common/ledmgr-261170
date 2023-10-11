BUILD_PLATFORM := PLATFORM_RDKC

# Add dependent libraries

include ${RDK_PROJECT_ROOT_PATH}/utility/AppsRule.mak
LDFLAGS = $(LIBFLAGS)

INCPATH = ${RDK_PROJECT_ROOT_PATH}/opensource/include/dbus-1.0/
INCPATH += ${RDK_PROJECT_ROOT_PATH}/opensource/include/glib-2.0/
INCPATH += ${RDK_PROJECT_ROOT_PATH}/opensource/lib/glib-2.0/include/
INCPATH += ${RDK_PROJECT_ROOT_PATH}/opensource/include/gio-unix-2.0/
INCPATH += ${RDK_PROJECT_ROOT_PATH}/devicecontrol/specs_led/

CFLAGS += $(addprefix -I, $(INCPATH))
CFLAGS += -g -fPIC -Wall -std=c11
LDFLAGS += -lpthread -lm -lglib-2.0 -lgobject-2.0 -lgio-2.0


CFLAGS  += -std=c++11
CFLAGS  += -Wno-error
CFLAGS	+= -pthread
CFLAGS  += -fpermissive
CFLAGS  += -I${RDK_PROJECT_ROOT_PATH}/rdklogger/include
LDFLAGS += -Wl,-rpath-link=$(PROJ_ROOT)/vendor/img/fs/shadow_root/usr/lib
LDFLAGS += -D_POSIX_SOURCE -D_BSD_SOURCE  -Wl,--no-as-needed

RELEASE_TARGET = devicectrl
SRCS = specs_led/led_client.c specs_wifi/wpa_supplicant.c specs_bluez/DbusBluez.c device_monitor.c

OBJS = $(SRCS:.c=.o)

all: $(RELEASE_TARGET)

$(RELEASE_TARGET): ${OBJS}
	$(CXX) $^ $(LDFLAGS) -o $@
	$(STRIP) $(RELEASE_TARGET)
	
%.o : %.c
	$(CC) $(CFLAGS) -c  $< -o $@

clean:
	-${RM} ${RELEASE_TARGET} ${OBJS}
	
.PHONY: all clean
