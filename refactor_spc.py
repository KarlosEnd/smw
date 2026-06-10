import re

with open("src/smw_spc_player.cpp", "r") as f:
    code = f.read()

# 1. Replace typedef struct SmwSpcPlayer with class SmwSpcPlayer : public SpcPlayer
code = code.replace("typedef struct SmwSpcPlayer {\n  SpcPlayer base;", "class SmwSpcPlayer : public SpcPlayer {\npublic:")
code = code.replace("} SmwSpcPlayer;", "};\n")

# 2. Fix offsetof using base.
code = code.replace("offsetof(SmwSpcPlayer, base.", "offsetof(SmwSpcPlayer, ")

# 3. Add override declarations inside the class
class_insert = """
  SmwSpcPlayer();
  void initialize() override;
  void gen_samples() override;
  void upload(const uint8_t *data) override;
  void copy_vars(bool copy_to_ram) override;
"""
code = code.replace("  uint8 ram[65536]; // rest of ram", "  uint8 ram[65536]; // rest of ram\n" + class_insert)

# 4. Convert static functions to member functions
code = code.replace("static void SmwSpcPlayer_Initialize(SpcPlayer *p_in) {", "void SmwSpcPlayer::initialize() {\n  SpcPlayer *p_in = this;")
code = code.replace("static void SmwSpcPlayer_GenerateSamples(SpcPlayer *p_in) {", "void SmwSpcPlayer::gen_samples() {\n  SpcPlayer *p_in = this;")
code = code.replace("static void SmwSpcPlayer_Upload(SpcPlayer *p_in, const uint8_t *data) {", "void SmwSpcPlayer::upload(const uint8_t *data) {\n  SpcPlayer *p_in = this;")
code = code.replace("static void SmwSpcPlayer_CopyVariables(SpcPlayer *p_in, bool copy_to_ram) {", "void SmwSpcPlayer::copy_vars(bool copy_to_ram) {\n  SpcPlayer *p_in = this;")

# 5. Modify SmwSpcPlayer_Create
create_old = """SpcPlayer *SmwSpcPlayer_Create(void) {
  SmwSpcPlayer *p = (SmwSpcPlayer *)malloc(sizeof(SmwSpcPlayer));
  memset(p, 0, sizeof(SmwSpcPlayer));
  p->base.dsp = dsp_init(p->ram);
  p->base.ram = p->ram;
  p->base.initialize = &SmwSpcPlayer_Initialize;
  p->base.gen_samples = &SmwSpcPlayer_GenerateSamples;
  p->base.upload = &SmwSpcPlayer_Upload;
  p->base.copy_vars = &SmwSpcPlayer_CopyVariables;
  p->reg_write_history = 0;
  return &p->base;
}"""

create_new = """SmwSpcPlayer::SmwSpcPlayer() {
  memset((uint8_t*)this + sizeof(SpcPlayer), 0, sizeof(SmwSpcPlayer) - sizeof(SpcPlayer));
  dsp = dsp_init(ram);
  this->ram = ram;
  reg_write_history = 0;
}

SpcPlayer *SmwSpcPlayer_Create(void) {
  return new SmwSpcPlayer();
}"""

if create_old in code:
    code = code.replace(create_old, create_new)
else:
    # If it's slightly different, we replace manually
    pass

# We also need to fix occurrences where the class is accessed
code = code.replace("p->base.dsp", "p->dsp")
code = code.replace("p->base.ram", "p->ram")
code = code.replace("p->base.input_ports", "p->input_ports")
code = code.replace("p->base.port_to_snes", "p->port_to_snes")

with open("src/smw_spc_player.cpp", "w") as f:
    f.write(code)

print("Done refactoring smw_spc_player.cpp")
