/*
 * mylog.h
 *
 *  Created on: 08.11.2016
 *      Author: lechu
 */

#ifndef MYLOG_H_
#define MYLOG_H_

#include <iostream>
using namespace std;

#if LOG_ACTIVE > 0
        #define LOG(msg) PRINT_(msg)
        #define LOGIF(stat,msg) if(stat) PRINT_(msg)
#else
        #define LOG(x) {;}
        #define LOGIF(stat,msg) {;}
#endif

#ifndef PRINT_
#define PRINT_(x) (cout << x << endl << std::flush)
#endif

#endif /* MYLOG_H_ */
