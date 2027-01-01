
_CFLAGS = -O2 -Wall -Wextra -fno-strict-aliasing -fno-exceptions \
	-DDEBUG -fPIC -D_POSIX_C_SOURCE=200809L #-DNDEBUG -g

# -DJW_NO_LOG_LOC

CFLAGS = $(_CFLAGS) -std=c11
CXXFLAGS = $(_CFLAGS) -std=c++14 -fno-rtti
LDFLAGS = -s #-Wl,--trace

INCLUDE = \
	-I/usr/include \
	-I/usr/local/include \
	-Ijwstrm-core/include \
	-Ijwstrm-core/src \
	-Ijwcxx/jwcxx-core/include \
	-Ijwcxx/jwcxx-utils/include

CXX_INCLUDE = 

SRC = src
BUILD = build
TESTS = tests
BIN = bin
LIB = lib
LDLIB = -Ljwcxx/lib -Llib
LD_C_LIBS = -lz -ljwcxx
LD_CXX_LIBS = -lgcc -lgcc_s -lstdc++ -lfmt


CC = gcc
CXX = g++

all: $(LIB)/libjwstrm.so \
	$(LIB)/libjwstrm.so \
	$(BIN)/jw-cat $(BIN)/jw-cat1 \
	$(BIN)/jw-copy $(BIN)/jw-copy-fdstrm $(BIN)/jw-copy-cstdio $(BIN)/jw-copy-ios $(BIN)/jw-copy-fd \
	$(BIN)/jw-strm

JWSTRM_SRC = jwstrm-core/src/jwstrm
JWSTRM_BULID = $(BUILD)/jwstrm

JWSTRM_SRCS := $(wildcard $(JWSTRM_SRC)/*.cxx)
JWSTRM_OBJS := $(patsubst $(JWSTRM_SRC)/%.cxx, $(JWSTRM_BULID)/%.o, $(JWSTRM_SRCS))

$(JWSTRM_BULID)/%.o: $(JWSTRM_SRC)/%.cxx | $(JWSTRM_BULID)
	$(CXX) -c -o $@ $< $(CXXFLAGS) $(INCLUDE) $(CXX_INCLUDE) \
		-fvisibility=hidden \
		-fvisibility-inlines-hidden \
		-DJW_BUILD_DLL

# export LD_LIBRARY_PATH=$(pwd)/bin:$LD_LIBRARY_PATH

$(LIB)/libjwstrm.so: $(JWSTRM_OBJS) | $(LIB)
	$(CXX) -shared $^ -o $@.2 $(LDFLAGS) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS)
	ln -sf libjwstrm.so.2 $@
	nm -D --defined-only $(LIB)/libjwstrm.so.2 > $(LIB)/libjwstrm.so.exports.txt

exports:
	nm -D --defined-only $(LIB)/libjwstrm.so > $(LIB)/libjwstrm.so.exports.txt

$(JWSTRM_BULID):
	mkdir -p $@

$(BIN)/jw-cat: $(TESTS)/jw-cat.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(LDFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm 

$(BIN)/jw-copy: $(TESTS)/jw-copy.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(LDFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-strm: $(TESTS)/jw-strm.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(LDFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-copy-fdstrm: $(TESTS)/jw-copy-fdstrm.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(LDFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-copy-cstdio: $(TESTS)/jw-copy-cstdio.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(LDFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-copy-ios: $(TESTS)/jw-copy-ios.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(LDFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-copy-fd: $(TESTS)/jw-copy-fd.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(LDFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm


$(BIN)/jw-cat1: $(TESTS)/jw-cat.c | $(BIN)
	$(CC) -o $@ $< $(CFLAGS) $(LDFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm


clean:
	rm -rf build/*
