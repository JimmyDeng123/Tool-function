//
// Created by SISI5 on 2025/7/28.
//

#ifndef FORREST_INCLUDE_FORREST_FORREST_H
#define FORREST_INCLUDE_FORREST_FORREST_H

#ifdef _WIN32
#ifdef FORREST_EXPORTS
#define FORREST_API __declspec(dllexport)
#else
#define FORREST_API __declspec(dllimport)
#endif
#else
#define FORREST_API
#endif

#endif //FORREST_INCLUDE_FORREST_FORREST_H


