/*
 * SplitPrg.cpp
 *
 *  Created on: 08.11.2016
 *      Author: lechu
 */

#include "SplitPrg.h"
#include <fcntl.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "config.h"

int pipefd[2];
SplitResult splitRes;

bool setNonBlocking(int descr){
	int flags = fcntl(descr, F_GETFL, 0);
	if (-1 == flags) flags = 0;
	int result = fcntl(descr, F_SETFL, flags | O_NONBLOCK);
	if (result == -1){
		LOG("setNonBlocking - ERROR");
	}
	return result;
}


// jesli zwroci true to jest to proces odczytu do pipe, false - zapisu
bool split(){
	pid_t cpid;
	if (pipe(pipefd) == -1) {
		perror("pipe error");
		exit(EXIT_FAILURE);
	}

	splitRes.pipeToWrite = &pipefd[1];
	splitRes.pipeToRead = &pipefd[0];



	// nowy proces
	cpid = fork();
	if (cpid == -1) {
		perror("fork() - Nie udalo sie rozdzielic programu!");
		exit(EXIT_FAILURE);
	}

	if (cpid == 0) {    /* Child reads from pipe */
		close(*splitRes.pipeToWrite);          /* Close unused write end */
		splitRes.isReadProcess = true;
		setNonBlocking(*splitRes.pipeToRead);

	} else {            /* Parent writes argv[1] to pipe */
		close(*splitRes.pipeToRead);          /* Close unused read end */
		splitRes.isReadProcess = false;
		setNonBlocking(*splitRes.pipeToWrite);
	}
	return splitRes.isReadProcess;
}




int pipeRead(unsigned char * buf, size_t len){
	int readed = 0;
	if(len > 0){
		if (read(*splitRes.pipeToRead, buf++, len) > 0){
			readed++;
		}
	}
	return readed;
}

int pipeWrite(const unsigned char *buf, size_t len){
	int written = 0;
	if(len > 0){
		written = write(*splitRes.pipeToWrite, buf, len);
	}
	return written;
}

void cleanup(){
	if (splitRes.isReadProcess){
		close(*splitRes.pipeToRead);
	}else{
		close(*splitRes.pipeToWrite);
	}
}
