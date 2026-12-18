EE_BIN = OpenGM-PS2.elf
EE_OBJS = main.o gm_form.o ogt_texture.o
EE_INCS = -I$(GSKIT)/include
EE_LDFLAGS = -L$(GSKIT)/lib
EE_LIBS = -lgskit -ldmakit -lpad -ldebug

all: $(EE_BIN)

clean:
	rm -f $(EE_BIN) $(EE_OBJS)

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
