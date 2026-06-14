CC=g++
CFLAGS=-Wall -g -std=c++17

.SUFFIXES: .o .cpp .h

SRC_DIRS = ./ ./benchmarks/ ./concurrency_control/ ./storage/ ./system/
INCLUDE = -I. -I./benchmarks -I./concurrency_control -I./storage -I./system

CFLAGS += $(INCLUDE) -D NOGRAPHITE=1 -Werror -Wno-stringop-truncation -Wno-error=unused-variable -O3
LDFLAGS = -Wall -L. -L./libs -no-pie -pthread -lrt -std=c++17 -ljemalloc
LDFLAGS += $(CFLAGS)

# Boost fibers section start
BOOST_ROOT  ?= /home/tarasska/itmo_master/diploma/repos/nasl-tools/external/boost
BOOST_INC    = $(BOOST_ROOT)/include
BOOST_LIB    = $(BOOST_ROOT)/lib

CFLAGS      += -I$(BOOST_INC)
LDFLAGS     += -L$(BOOST_LIB) -lboost_fiber -lboost_context \
               -Wl,-rpath,$(BOOST_LIB)
# Boost fibers section end

CPPS = $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)*.cpp))
OBJS = $(CPPS:.cpp=.o)
DEPS = $(CPPS:.cpp=.d)

all:rundb

rundb : $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

-include $(OBJS:%.o=%.d)

%.d: %.cpp
	$(CC) -MM -MT $*.o -MF $@ $(CFLAGS) $<

%.o: %.cpp
	$(CC) -c $(CFLAGS) -o $@ $<

.PHONY: clean
clean:
	rm -f rundb $(OBJS) $(DEPS)
