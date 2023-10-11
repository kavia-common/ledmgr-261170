##########################################################################
# If not stated otherwise in this file or this component's LICENSE
# file the following copyright and licenses apply:
#
# Copyright 2019 RDK Management
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
##########################################################################

BUILD_PLATFORM := PLATFORM_RDKC

# Add dependent libraries
CFLAGS += -Wno-error
CFLAGS  += -I$(PROJ_ROOT)/share/sc_config -I$(PROJ_ROOT)/share/sc_config/include -I$(PROJ_ROOT)/share/libsccomm/inc
CFLAGS += -I$(RDK_PROJECT_ROOT_PATH)/libsyswrapper/source/
LIBFLAGS += -L$(RDK_PROJECT_ROOT_PATH)/libsyswrapper/source/.libs/ -lsecure_wrapper
CFLAGS  += -I${RDK_PROJECT_ROOT_PATH}/rdklogger/include
LIBFLAGS += -L$(RDK_PROJECT_ROOT_PATH)/rdklogger/src/.libs/ -lrdkloggers
LIBFLAGS += -L$(RDK_PROJECT_ROOT_PATH)/opensource/lib -llog4c
LDFLAGS = $(LIBFLAGS)
CXXFLAGS = $(CFLAGS)

ifeq ($(XCAM_MODEL), XHV1)
CFLAGS += -DCHIME -fPIC
LDFLAGS += -L${RDK_FSROOT_PATH}/share/libsccomm/bin -lsccomm
LDFLAGS += -L${RDK_FSROOT_PATH}/vendor/img/fs/shadow_root/usr/local/lib -lmxml
endif

INCPATH = ${RDK_PROJECT_ROOT_PATH}/opensource/include/dbus-1.0/
INCPATH += ${RDK_PROJECT_ROOT_PATH}/opensource/include/glib-2.0/
INCPATH += ${RDK_PROJECT_ROOT_PATH}/opensource/lib/glib-2.0/include/
INCPATH += ${RDK_PROJECT_ROOT_PATH}/opensource/include/gio-unix-2.0/
INCPATH += ./libled/

CFLAGS += $(addprefix -I, $(INCPATH))
CFLAGS += -g -Wall
LDFLAGS += -L${RDK_PROJECT_ROOT_PATH}/opensource/lib/
LDFLAGS += -L./libled/
LDFLAGS += -lpthread -lm -lz 
LDFLAGS += -lglib-2.0 -lgobject-2.0 -lgio-2.0 -lgmodule-2.0
LDFLAGS += -lintl -liconv -lffi
SRCS_LED = ledmgr_server.c
OBJS = $(SRCS_LED:.c=.o)

all: ledmgrmain

ledmgrmain: ${OBJS}
	$(CXX) $^ $(LDFLAGS) -lledmgr -o $@
%.o : %.c
	$(CC) $(CFLAGS) -c  $< -o $@

%.o: %.cpp
	$(CXX) $(CFLAGS) -c -g -std=c++11 -Wextra $< -o $@

clean:
	-${RM} ledmgrmain $(DEBUG_TARGET) ${OBJS} ${OBJS_CPP}

.PHONY: all clean
