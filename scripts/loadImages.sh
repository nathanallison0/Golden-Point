#!/usr/bin/env bash

set -e

IMAGE_DIR="./realRaycast/graphics"
OUTPUT="./realRaycast/data/src/imagesRaw.c"
MACRO_OUTPUT="./realRaycast/data/include/imagesRaw.h"

echo "#ifndef _GPOINT_DATA_IMAGES_H_" > $MACRO_OUTPUT
echo -e "#define _GPOINT_DATA_IMAGES_H_\n" >> $MACRO_OUTPUT
echo -e "#include <images.h>\n" >> $MACRO_OUTPUT
echo -e "extern image images[];\n" >> $MACRO_OUTPUT

echo -e "#include <images.h>\n" > $OUTPUT

# Declare array
echo -e "image images[] = {\n\t#if !__VSCODE__" >> $OUTPUT

macros=""
i=0
for image in $@; do
    # Add macro
    macros="${macros}#define image_$image $i\n"

    path=$IMAGE_DIR/$image.png
    echo "path: $path"
    if [ -e $path ]; then
        scripts/pngToImage.sh $path >> $OUTPUT
    else
        echo "error: $path does not exist"
        exit 1
    fi

    if [ $(( $i + 1 )) -lt "$#" ]; then
        echo , >> $OUTPUT
    fi

    ((i++))
done

# Close array
echo -e "\n\t#endif\n};" >> $OUTPUT

# Add macros
echo -e "$macros" >> $MACRO_OUTPUT
echo "#endif" >> $MACRO_OUTPUT