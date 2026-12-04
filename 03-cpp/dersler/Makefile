CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -g

# İçinde .cpp dosyası olan ders klasörleri (ör. 02-merhaba-dunya)
DERSLER   := $(sort $(patsubst %/,%,$(dir $(wildcard */*.cpp))))
PROGRAMLAR := $(addsuffix /program,$(DERSLER))

all: $(PROGRAMLAR)

# Bir klasördeki tüm .cpp dosyaları birlikte derlenir (header + implementasyon dersleri için).
.SECONDEXPANSION:
%/program: $$(wildcard $$*/*.cpp) $$(wildcard $$*/*.h) $$(wildcard $$*/*.hpp)
	$(CXX) $(CXXFLAGS) $(wildcard $*/*.cpp) -o $@

# "make 17" gibi ders numarasıyla tek bir dersi derler.
NUMARALAR := $(foreach d,$(DERSLER),$(firstword $(subst -, ,$(d))))
$(NUMARALAR):
	@$(MAKE) --no-print-directory $(filter $@-%,$(DERSLER))/program

clean:
	rm -f */program

.PHONY: all clean $(NUMARALAR)
