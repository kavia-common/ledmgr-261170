BUILD_PLATFORM := PLATFORM_RDKC

# Add dependent libraries

RELEASE_TARGET = fifoServer
SRCS = fifoServer.c
OBJS = $(SRCS:.c=.o)

all: $(RELEASE_TARGET)  install

$(RELEASE_TARGET): ${OBJS}
	$(CXX) $^ -o $@
	$(STRIP) $(RELEASE_TARGET)
	
%.o : %.c
	$(CC) $(CFLAGS) -c  $< -o $@


install:
	echo "Debug symbol created for $(RELEASE_TARGET)"

clean:
	-${RM} ${RELEASE_TARGET} $(DEBUG_TARGET) ${OBJS} ${OBJS_CPP}
	
.PHONY: all clean
