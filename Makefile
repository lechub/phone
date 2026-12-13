MPV_CFLAGS =	$(shell pkg-config --cflags mpv)
MPV_LIBS =	$(shell pkg-config --libs mpv)

CXXFLAGS =	-std=c++20 -O2 -g -Wall -fmessage-length=0 $(MPV_CFLAGS)

OUT_DIR =	out
OBJS =		$(addprefix $(OUT_DIR)/, phone.o config.o Dial.o main.o mygpio.o SplitPrg.o Scenario.o)

LIBS = -lgpiodcxx -lgpiod $(MPV_LIBS)

TARGET =	$(OUT_DIR)/phone

$(TARGET):	$(OBJS)
	$(CXX) -o $(TARGET) $(OBJS) $(LIBS)

$(OUT_DIR)/%.o: %.cpp | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(OUT_DIR)/config.o $(OUT_DIR)/Scenario.o: MpvClient.hpp

$(OUT_DIR):
	mkdir -p $@

all:	$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
