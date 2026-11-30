#include <string.h>
#include "field.h"

void fieldInit(game_t * gameStructure) {
    memset(gameStructure->cells,0,sizeof(gameStructure->cells));
}