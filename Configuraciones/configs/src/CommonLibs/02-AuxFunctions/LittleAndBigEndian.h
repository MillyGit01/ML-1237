#ifndef LITTLEANDBIGENDIAN_H
#define LITTLEANDBIGENDIAN_H

void Swap_n_Bytes(const void* orig,void* dest,int n_bytes)
{
    for (int i=0;i<n_bytes;i++)
        ((char*) dest)[i]=((const char*) orig)[n_bytes-i-1];
}

template<typename T> T SwapBytes(T dato)
{
    T result;
    Swap_n_Bytes(&dato,&result,sizeof(T));
    return result;
}


#endif // LITTLEANDBIGENDIAN_H
