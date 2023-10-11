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

# Add dependent libraries
#USE_SYSUTILS = yes
#USE_LIBSYSWRAPPER = yes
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
CXXFLAGS += -DCHIME -fPIC
LDFLAGS += -L$(RDK_FSROOT_PATH)/share/libsccomm/bin -lsccomm
LDFLAGS += -L${RDK_FSROOT_PATH}/vendor/img/fs/shadow_root/usr/local/lib -lmxml
endif
BUILD_PLATFORM := PLATFORM_RDKC

# Cross Compiler Path for RDKC
ifeq ($(BUILD_PLATFORM), PLATFORM_RDKC)
CC = @echo " [CXX] $<" ; $(CXX)
endif
#If platform is not RDKC, assign respective Cross Compiler path to CC

SRCS = ledmgr.c ledmgrlogger.c ledhal.c
OBJDIR=obj
OBJS=$(patsubst %.c, $(OBJDIR)/%.o, $(SRCS))
CXXFLAGS += -std=c++11
$(OBJDIR)/%.o: %.c
	@[ -d $(OBJDIR) ] || mkdir -p $(OBJDIR)
	$(CC) -c $(CXXFLAGS) $< -o $@

libledmgr.so: $(OBJS)
	@[ -d $(OBJDIR) ] || mkdir -p $(OBJDIR)
	$(CC) -shared $(OBJS) $(LDFLAGS) -o $@

clean:
	rm -rf $(OBJDIR)
	rm -f libledmgr.so

.PHONY: all clean
