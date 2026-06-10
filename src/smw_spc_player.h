#pragma once
#include "types.h"

typedef struct Dsp Dsp;
class SpcPlayer {
public:
  Dsp *dsp;
  uint8 *ram;
  uint8 input_ports[4];
  uint8 port_to_snes[4];

  virtual ~SpcPlayer() = default;
  virtual void initialize() = 0;
  virtual void gen_samples() = 0;
  virtual void upload(const uint8_t *data) = 0;
  virtual void copy_vars(bool copy_to_ram) = 0;
};


SpcPlayer *SmwSpcPlayer_Create(void);
SpcPlayer *SmasSpcPlayer_Create(void);

