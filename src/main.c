#include <stdio.h>
#include <string.h>
#include <sqlite3.h>
#include <stdarg.h.>
#include <unistd.h>
#define COMMAND_BUFFSIZE 32


typedef struct s_state{
    // state machine
}t_state;
char* fsex(){
    char* path = strcat("/home/", strcat(getlogin(), ".config/membrane/vokabs.db"));
    sqlite3_open(path, NULL);
    return NULL;
}


int main(){
    char buff[1024][COMMAND_BUFFSIZE];
    size_t i;
    while(1){
        printf(">> ");
        scanf("%1024s", buff[i]);
        if(buff[i][1023]!=0){ printf("\e[1;33mWARNING: \e[0;33moverflow!\e[0m\n"); continue; };
        buff[i][1024] = '\0';
        if(!strcmp(buff[i], "exit")){
            printf("bye :3!\n");
            break;
        }else{
            // printf("got: %s\n", buff[i]);
        }
    }
    return 0;
}
