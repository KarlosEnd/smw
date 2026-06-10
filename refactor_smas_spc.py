import re

with open("smb1/smb1_spc_player.cpp", "r") as f:
    code = f.read()

# 1. Replace typedef struct SmasSpcPlayer with class SmasSpcPlayer : public SpcPlayer
code = code.replace("typedef struct SmasSpcPlayer {\n  SpcPlayer base;", "class SmasSpcPlayer : public SpcPlayer {\npublic:")
code = code.replace("} SmasSpcPlayer;", "};\n")

# 2. Fix offsetof using base.
code = code.replace("offsetof(SmasSpcPlayer, base.", "offsetof(SmasSpcPlayer, ")

# 3. Add override declarations inside the class
class_insert = """
  SmasSpcPlayer();
  void initialize() override;
  void gen_samples() override;
  void upload(const uint8_t *data) override;
  void copy_vars(bool copy_to_ram) override;
"""
code = code.replace("  uint8 ram[65536]; // rest of ram", "  uint8 ram[65536]; // rest of ram\n" + class_insert)

# 4. Convert static functions to member functions
code = code.replace("static void SmasSpcPlayer_Initialize(SpcPlayer *p_in) {", "void SmasSpcPlayer::initialize() {\n  SpcPlayer *p_in = this;")
code = code.replace("static void SmasSpcPlayer_GenerateSamples(SpcPlayer *p_in) {", "void SmasSpcPlayer::gen_samples() {\n  SpcPlayer *p_in = this;")
code = code.replace("static void SmasSpcPlayer_Upload(SpcPlayer *p_in, const uint8_t *data) {", "void SmasSpcPlayer::upload(const uint8_t *data) {\n  SpcPlayer *p_in = this;")
code = code.replace("static void SmasSpcPlayer_CopyVariables(SpcPlayer *p_in, bool copy_to_ram) {", "void SmasSpcPlayer::copy_vars(bool copy_to_ram) {\n  SpcPlayer *p_in = this;")

# 5. Modify SmasSpcPlayer_Create
create_old = """SpcPlayer *SmasSpcPlayer_Create(void) {
  SmasSpcPlayer *p = (SmasSpcPlayer *)malloc(sizeof(SmasSpcPlayer));
  memset(p, 0, sizeof(SmasSpcPlayer));
  p->base.dsp = dsp_init(p->ram);
  p->base.ram = p->ram;
  p->base.initialize = &SmasSpcPlayer_Initialize;
  p->base.gen_samples = &SmasSpcPlayer_GenerateSamples;
  p->base.upload = &SmasSpcPlayer_Upload;
  p->base.copy_vars = &SmasSpcPlayer_CopyVariables;
  p->reg_write_history = 0;
  return &p->base;
}"""

create_new = """SmasSpcPlayer::SmasSpcPlayer() {
  memset((uint8_t*)this + sizeof(SpcPlayer), 0, sizeof(SmasSpcPlayer) - sizeof(SpcPlayer));
  dsp = dsp_init(ram);
  this->ram = ram;
  reg_write_history = 0;
}

SpcPlayer *SmasSpcPlayer_Create(void) {
  return new SmasSpcPlayer();
}"""

if create_old in code:
    code = code.replace(create_old, create_new)
else:
    # We might need to replace it more flexibly if formatting is different.
    pass

# Replace p->base
code = code.replace("p->base.dsp", "p->dsp")
code = code.replace("p->base.ram", "p->ram")
code = code.replace("p->base.input_ports", "p->input_ports")
code = code.replace("p->base.port_to_snes", "p->port_to_snes")

with open("smb1/smb1_spc_player.cpp", "w") as f:
    f.write(code)

print("Done refactoring smb1_spc_player.cpp")
