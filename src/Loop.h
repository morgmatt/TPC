#ifndef Loop_h
#define Loop_h

#include "T2KConstants.h"
#include "RootWriter.h"

int Loop(int w,int h);
int AnalyzeEvent(int ev0);
int WriteEvent(int ev0, RootWriter& writer);
void scan();
void SinglePassEventLoop();
#endif
