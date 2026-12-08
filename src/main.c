#include <stdio.h>
#include <string.h>
#include <sqlite3.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<readline/readline.h>
#include<readline/history.h>
#include <stdlib.h>
#define COMMAND_BUFFSIZE 32
#define ERRC(eval, code, fmt) fprintf(stderr, "%s: %s\n", fmt, strerror(code));exit(eval);


static char* CONFIG_PATH(){
    if(getlogin()==0){
        ERRC(1, 1, "could not get user: ");
    }
    char* a = malloc(sizeof(char)*(6+strlen(getlogin())+18+1));
    memcpy(a, "/home/\0", 7);
    strcat(a, getlogin());
    strcat(a,"/.config/membrane/");
    return a;
}
static char* DB_PATH(){
    if(getlogin()==0){
        ERRC(1, 1, "could not get user: ");
    }
    char* a = malloc(sizeof(char)*(6+strlen(getlogin())+27+1));
    memcpy(a, "/home/\0", 7);
    strcat(a, getlogin());
    strcat(a,"/.config/membrane/vocabs.db");
    return a;
}


typedef struct s_state{
    sqlite3* db;
    char state;
    char lang[32];
}t_state;
t_state setup(){
    t_state s; // BREAK: remember to fill every field
    char* dbp= DB_PATH();
    char* cp = CONFIG_PATH();
    if(access(dbp, F_OK)!=0){
        if(access(cp, F_OK)!=0){ mkdir(cp, 0640); } // rw- r-- 0
        int f = creat();
        printf("%d\n", f);
        close(f);
    }
    sqlite3_open_v2(dbp, &(s.db), SQLITE_OPEN_READONLY||SQLITE_OPEN_MEMORY||SQLITE_OPEN_EXRESCODE, NULL);
    s.state = 'a'; // lets go with alphabetic states. won't take too many and it's nice to visualize and debug

    free(dbp);
    free(cp);
    return s;
}
void poweroff(t_state s){
    sqlite3_close_v2(s.db);
    return;
}

enum e_newlang{
    MEMBRANE_DEFAULT=       0x00,
    MEMBRANE_OVERRIDE=      0x01,
};
int add_lang(char* name, int flags){
    // BREAK: setup needs to run before this to ensure the needed structures (e.g. files, dirs) exist
    // SANI: not checked if name is null terminated
    if(strlen(name)>(1024-13-71)){
        fprintf(stderr, "\e[1;31mERROR: \e[0;31myour language really 939 characters long? (language not created due to buffer overflow)\n\e[0m");
    }
    char* dp = DB_PATH();
    sqlite3* wdb;
    "%d\n", sqlite3_open_v2(dp, &wdb, SQLITE_OPEN_CREATE|SQLITE_OPEN_READWRITE|SQLITE_OPEN_EXRESCODE, NULL);
    char sql[1024] = "CREATE TABLE IF NOT EXISTS ";
    strcat(sql, name);
    strcat(sql, " (ID INTEGER PRIMARY KEY, FID INTEGER, vocab TEXT UNIQUE)");
    printf("running %s\n", sql);
    char* err =NULL;
    int c = sqlite3_exec(wdb, sql, NULL, NULL, &err);
    if(c!=SQLITE_OK){
        fprintf(stderr, "\e[1;31mERROR %d: \e[0;31mwhile creating table \e[0;32m\"%s\"\e[0;31m: %s\e[0m\n", c, name, err);
        return c;
    }
    free(dp);
    free(err);
    sqlite3_close_v2(wdb);
    return 0;
}
char* fetch_string_eng_x(t_state s){
    return NULL;
}


t_state step(t_state s, char* line){
    char** args=NULL;
    if(strcmp(line, "newlang ")>0){
        args = malloc(sizeof(char*)*1);
        args[0] = malloc(strlen(line)-strlen("newlang ")+1);
        strncpy(args[0], (line+strlen("newlang ")), strlen(line)-strlen("newlang ")+1);
        printf("\e[1;32mMaking: \e[0;32m%s\e[0m\n", args[0]);
        add_lang(args[0], MEMBRANE_DEFAULT);

        free(args[0]);
    }
    if(args)
        free(args);
    return s;
}
int main(){
    stifle_history(32);
    char* buff;
    t_state s = setup();
    sqlite3_initialize();
    while(1){
        buff = readline(">>");
        add_history(buff);
        if(!strcmp(buff, "exit")){
            printf("bye :3!\n");
            free(buff);
            break;
        }else{
            // printf("got: %s\n", buff[i]);
        }
        step(s, buff);
        free(buff);
    }
    poweroff(s);
    sqlite3_shutdown();
    return 0;
}

