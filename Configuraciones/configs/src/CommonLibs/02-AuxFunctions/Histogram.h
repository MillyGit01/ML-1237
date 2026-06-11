/********************************************************************
============================================================================
 Name        : Histogram.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 25-7-2017
 Copyright   : 2017 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2017, DSI+

All rights reserved.

Redistribution and use in source and/or binary forms, with or without
modification, are NOT permitted without specific prior written permission.

Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

Neither the name of DSI+ nor the names of its contributors
may be used to endorse or promote products derived from this
software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

********************************************************************/
#ifndef HISTOGRAM_H
#define HISTOGRAM_H

#include <algorithm>
#include <limits>
#include <algorithm>
#include <vector>
#include <unordered_map>

namespace  std {

    template<class T>
    class Histogram
    {
    public:
        static vector<int> HistogramFixSize(vector<T> dataIn, int numberOfBars, T &mx, T &mn)
        {
            mx=-1e9;
            mn=1e9;
            for(T d : dataIn)
            {
                if(mx < d)
                    mx = d;
                if(mn > d)
                    mn = d;
            }
            T stepSize = (mx-mn)/numberOfBars;
            vector<int> out(numberOfBars, 0);
            for(T d : dataIn)
            {
                int p = (int)((d-mn)/stepSize);
                if(p >= numberOfBars)
                    p=numberOfBars-1;
                else if(p < 0)
                    p = 0;
                out[p] = out[p]+1;
            }
            return out;
        }
    };

}

#endif // HISTOGRAM_H
