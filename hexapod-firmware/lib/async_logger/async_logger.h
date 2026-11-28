// #ifndef ASYNC_LOGGER 

enum Status{
    Info=1,
    Warn=2,
    Error=3,
    CriticalError=4  
};

void log(char*message, int status);
