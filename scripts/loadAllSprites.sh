#!/usr/bin/env bash
SEPARATOR=:
SEPARATOR2=,
export ROT_SPRITE_FRAMES=8

DATA_OUTPUT="./realRaycast/data/src"
MACRO_OUTPUT="./realRaycast/data/include"

loaded_sprites=0
sprite_macros=""

SPRITE_OUTPUT="$DATA_OUTPUT/spritesRaw.c"
SPRITE_MACRO_OUTPUT="$MACRO_OUTPUT/spritesRaw.h"

loaded_anims=0
anim_macros=""
ANIM_OUTPUT="$DATA_OUTPUT/animDescsRaw.c"
ANIM_MACRO_OUTPUT="$MACRO_OUTPUT/animDescsRaw.h"

# Clear and prepare sprite array
echo -e "#ifndef _GPOINT_DATA_SPRITES_H_\n#define _GPOINT_DATA_SPRITES_H_\n" > $SPRITE_MACRO_OUTPUT

echo -e "#include \"sprites.h\"\n" >> $SPRITE_MACRO_OUTPUT
echo -e "extern sprite sprites[];\n" >> $SPRITE_MACRO_OUTPUT

echo -e "#include <sprites.h>\n" > $SPRITE_OUTPUT
echo "sprite sprites[] = {" >> $SPRITE_OUTPUT
echo -e "\t#if !__VSCODE__" >> $SPRITE_OUTPUT

# Clear and prepare animations
echo -e "#include <animDescsRaw.h>\n" > $ANIM_OUTPUT
# Add line comment to catch first comma
echo -e -n "anim_desc anim_descs[] = {\n//" >> $ANIM_OUTPUT

echo -e "#ifndef _GPOINT_DATA_ANIMS_H_" > $ANIM_MACRO_OUTPUT
echo -e "#define _GPOINT_DATA_ANIMS_H_\n" >> $ANIM_MACRO_OUTPUT
echo -e "#include <anim.h>\n" >> $ANIM_MACRO_OUTPUT
echo "extern anim_desc anim_descs[];" >> $ANIM_MACRO_OUTPUT

# Load sprites with macros
source ./scripts/loadSprites.sh ./realRaycast/graphics 1 $@

# Close sprite array and paste macros
echo -e "\n\t#endif" >> $SPRITE_OUTPUT
echo "};" >> $SPRITE_OUTPUT
echo -e $sprite_macros >> $SPRITE_MACRO_OUTPUT

echo "// loaded $loaded_sprites sprites" >> $SPRITE_MACRO_OUTPUT
echo "#endif" >> $SPRITE_MACRO_OUTPUT

# Close anim array and paste macros
echo -e "\n};" >> $ANIM_OUTPUT
echo -e "$anim_macros" >> $ANIM_MACRO_OUTPUT

echo -e "// loaded $loaded_anims anims\n" >> $ANIM_MACRO_OUTPUT
echo "#endif" >> $ANIM_MACRO_OUTPUT