#!/bin/sh

set -xe
Clang -Wall -Wextra -o nn nn.c -lm;
Clang -Wall -Wextra -o twice twice.c -lm ;
Clang -Wall -Wextra -o gates  gates.c -lm ;
Clang -Wall -Wextra -o xor  xor.c -lm ;
Clang -Wall -Wextra -o pyth  pythagoras_cham.c -lm ;
#Clang -Wall -Wextra -g -o main  main.c  -I/opt/homebrew/include  -L/opt/homebrew/lib  -lraylib  -framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo;

#./gates
#-lm is for math pressicion
 
#[[ 1 -eq 1 ]] && echo true || echo false
#[[ "${var}" == "string" ]] && ([[ "$(id -un)" == "root" ]] && echo ROOT || echo USER) || echo false
#in case you want to format stuff around
#clang-format -style=GNU -dump-config > .clang-format
