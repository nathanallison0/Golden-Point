#!/usr/bin/env bash
# ./scripts/loadAllSprites.sh \
# laserShot:0.025f,-y,-50 \
# smoke:0.05f,-y,-25 \
# plant:0.7f \
# guyForGameLaser:0.75f,-s \
# boxShaded:0.4f:0.5f,-y,-5 \
# laserHit:2,0.1f,-y,-50

# height_percent = (pixel_height * image_height) / GS
# pixel_height = (height_percent / GS) / image_height

boxArgs=0.512:0.64,-y,-5

./scripts/loadAllSprites.sh \
shot:0.016,-y,-50 \
smoke:0.064,-y,-25 \
boxShaded:$boxArgs \
boxHit:$boxArgs \
laserHit:2,0.064,-y,-50 \
guyForGame:0.045

echo "sprites finished"

./scripts/loadImages.sh sky weapon2ForGame
echo "images finished"