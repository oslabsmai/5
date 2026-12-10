CC = cc
CFLAGS = -O2 -std=c11 -Wall -Wextra -Wpedantic -Iinclude
BUILD = build

ifeq ($(shell uname),Darwin)
EXT = .dylib
LIBFLAGS = -dynamiclib -install_name @rpath/$(notdir $@)
RPATH = -Wl,-rpath,@loader_path
LDLIBS =
else
EXT = .so
LIBFLAGS = -shared -fPIC
RPATH = -Wl,-rpath,'$$ORIGIN'
LDLIBS = -ldl
endif

all: $(BUILD)/libimpl1$(EXT) $(BUILD)/libimpl2$(EXT) $(BUILD)/program1 $(BUILD)/program2

$(BUILD)/libimpl1$(EXT): lib1/lib1.c include/contracts.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(LIBFLAGS) -o $@ $<

$(BUILD)/libimpl2$(EXT): lib2/lib2.c include/contracts.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(LIBFLAGS) -o $@ $<

$(BUILD)/program1: program1/program1.c include/contracts.h $(BUILD)/libimpl1$(EXT)
	$(CC) $(CFLAGS) -o $@ $< -L$(BUILD) -limpl1 $(RPATH)

$(BUILD)/program2: program2/program2.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

run1: all
	cd $(BUILD) && ./program1

run2: all
	cd $(BUILD) && ./program2

demo: all
	@echo "--- program1 ---"
	@cd $(BUILD) && ./program1 < ../example/input.txt
	@echo "--- program2 ---"
	@cd $(BUILD) && ./program2 < ../example/input.txt

clean:
	rm -rf $(BUILD)

.PHONY: all run1 run2 demo clean
