
_CFLAGS = -O2 -Wall -Wextra -fno-strict-aliasing -fno-exceptions \
	-DDEBUG -fPIC #-DNDEBUG -g

# -DJW_NO_LOG_LOC

CFLAGS = $(_CFLAGS) -std=c11
CXXFLAGS = $(_CFLAGS) -std=c++14 -fno-rtti
LDFLAGS = -s #-Wl,--trace

INCLUDE = \
	-Ijwstrm-core/include \
	-Ijwstrm-core/src \
	-Ijwcxx/include-win32 \
	-Ijwcxx/jwcxx-core/include \
	-Ijwcxx/jwcxx-utils/include

CXX_INCLUDE = -IC:/John_Wood/DevTools/etl/etl-20.49.0/include


SRC = src
BUILD = build-win32
TESTS = tests
BIN = bin-win32
LIB = lib-win32
LDLIB = -Ljwcxx/lib-win32 -Llib-win32
LD_C_LIBS = -lmman -lz -ljwcxx -lfmt-c
LD_CXX_LIBS = -lgcc -lgcc_s -lstdc++ -lfmt


CC = gcc
CXX = g++

all: $(BIN)/libjwstrm-2.dll \
	$(BIN)/jw-cat $(BIN)/jw-cat1\
	$(BIN)/jw-copy $(BIN)/jw-copy-fdstrm $(BIN)/jw-copy-cstdio $(BIN)/jw-copy-ios $(BIN)/jw-copy-fd \
	$(BIN)/jw-strm $(BIN)/jw-str $(BIN)/jw-fmtc

JWSTRM_SRC = jwstrm-core/src/jwstrm
JWSTRM_BULID = $(BUILD)/jwstrm

JWSTRM_SRCS := $(wildcard $(JWSTRM_SRC)/*.cxx)
JWSTRM_OBJS := $(patsubst $(JWSTRM_SRC)/%.cxx, $(JWSTRM_BULID)/%.o, $(JWSTRM_SRCS))

$(JWSTRM_BULID)/%.o: $(JWSTRM_SRC)/%.cxx | $(JWSTRM_BULID)
	$(CXX) -c -o $@ $< $(CXXFLAGS) $(INCLUDE) $(CXX_INCLUDE) \
		-fvisibility=hidden \
		-fvisibility-inlines-hidden \
		-DJW_BUILD_DLL

#	-DJWSTRM_PURE_INTERFACE


$(BIN)/libjwstrm-2.dll: $(JWSTRM_OBJS) | $(BIN)
	$(CXX) -shared $^ -o $@ $(LDFLAGS) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) \
		-Wl,--kill-at \
		-Wl,--out-implib,$(LIB)/libjwstrm.dll.a \
		-Wl,--output-def,$(LIB)/libjwstrm.dll.def

$(JWSTRM_BULID):
	mkdir -p $@

$(BIN)/jw-cat: $(TESTS)/jw-cat.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-fmtc: $(TESTS)/jw-fmt.c $(TESTS)/jw_fmtbuf.c | $(BIN)
	$(CC) -o $@ $^ $(CFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm


$(BIN)/jw-copy: $(TESTS)/jw-copy.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-copy-fdstrm: $(TESTS)/jw-copy-fdstrm.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-copy-cstdio: $(TESTS)/jw-copy-cstdio.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-copy-ios: $(TESTS)/jw-copy-ios.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-copy-fd: $(TESTS)/jw-copy-fd.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-strm: $(TESTS)/jw-strm.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm

$(BIN)/jw-str: $(TESTS)/jw-str.cxx | $(BIN)
	$(CXX) -o $@ $< $(CXXFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm


$(BIN)/jw-cat1: $(TESTS)/jw-cat.c | $(BIN)
	$(CC) -o $@ $< $(CFLAGS) $(INCLUDE) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) -ljwstrm


clean:
	rm -rf build/*
