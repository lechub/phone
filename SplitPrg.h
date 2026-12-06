/*
 * SplitPrg.h
 *
 *  Created on: 08.11.2016
 *      Author: lechu
 */

#ifndef SPLITPRG_H_
#define SPLITPRG_H_

#include <stdio.h>

typedef struct{
	bool isReadProcess;
	int * pipeToRead;
	int * pipeToWrite;
}SplitResult;

bool split();
int pipeWrite(const unsigned char *buf, size_t len);
int pipeRead(unsigned char *buf, size_t len);
void cleanup();

#endif /* SPLITPRG_H_ */
