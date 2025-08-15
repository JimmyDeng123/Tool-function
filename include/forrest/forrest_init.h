//
// Created by SISI5 on 2025/8/6.
//

#include "forrest/forrest.h"

#ifndef FORREST_INCLUDE_FORREST_FORREST_INIT_H
#define FORREST_INCLUDE_FORREST_FORREST_INIT_H


namespace forrest {
FORREST_API void FORREST_PRE_INIT();

FORREST_API void FORREST_INIT();

}


#define INIT_DEL(name) namespace name{ \
void PreInitModule(); \
void init(); \
}

#endif //FORREST_INCLUDE_FORREST_FORREST_INIT_H
