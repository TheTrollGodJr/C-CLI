#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARGS 64

typedef struct {
    char* flag;
    char* longFlag;
    char* value;
    char* help;
    bool required;
    bool isBool;
} ArgMap;

typedef struct {
    char* argName;
    char* help;
    char** values;
    bool required;
    bool isCommand;
    int commandArgCount;
} ArgPos;

typedef struct {
    int flagLength;
    int posLength;
    ArgMap args[MAX_ARGS];
    ArgPos positional[MAX_ARGS];
} Args;

Args globalArgs = {0, 0, {NULL}, {NULL}};
char* processName;

void addFlag(char* flag, char* longFlag, char* defaultValue, char* help, bool required, bool isBool) {
    
    if (flag == NULL && longFlag == NULL) {
        fprintf(stderr, "Error: Cannot define new argument with NULL flags");
        exit(EXIT_FAILURE);
    }

    if (globalArgs.flagLength >= MAX_ARGS) {
        fprintf(stderr, "Error: Argument flags exceeded max length");
        exit(EXIT_FAILURE);
    }

    if (help == NULL) help = "";

    globalArgs.args[globalArgs.flagLength] = (ArgMap){flag, longFlag, defaultValue, help, required, isBool};
    globalArgs.flagLength++;

    return;
}

void addCommand(char* commName, char* help, bool required, int commandArgCount) {
    
    if (commName == NULL) {
        fprintf(stderr, "Error: Cannot define new command with NULL name");
        exit(EXIT_FAILURE);
    }

    if (globalArgs.posLength > MAX_ARGS) {
        fprintf(stderr, "Error: Positional arguments exceeded max length");
        exit(EXIT_FAILURE);
    }

    if (commandArgCount <= 0) {
        fprintf(stderr, "Error: Commands cannot accept a 0 or negative amount of values");
        exit(EXIT_FAILURE);
    }

    if (help == NULL) help = "";

    globalArgs.positional[globalArgs.posLength] = (ArgPos){commName, help, NULL, required, true, commandArgCount};
    globalArgs.posLength++;

    return;
}

void addPositional(char* argName, char* help, bool required) {
    // Add argName to the positional char array -- redefine the array w the new value
    if (argName == NULL) {
        fprintf(stderr, "Error: Cannot define new argument with NULL name");
        exit(EXIT_FAILURE);
    }

    if (globalArgs.posLength >= MAX_ARGS) {
        fprintf(stderr, "Error: Positional arguments exceeded max length");
        exit(EXIT_FAILURE);
    }

    if (help == NULL) help = "";

    globalArgs.positional[globalArgs.posLength] = (ArgPos){argName, help, NULL, required, false, 0};
    globalArgs.posLength++;

    return;
}

bool getBoolArg(char* argFlag) {

}

void getFlagArg(char* argFlag, char* saveVar) {

}

void getPositionalArg(char* argName, char* saveVar) {

}

void getCommandArg(char* argName, char** saveArray) {

}

void getProcessName(char** name, char* processPath) {
    int stop = 0;
    int iter = 0;
    for (int i = 0; i < strlen(processPath); i++) {
        if (processPath[i] == '\\') {
            processPath[i] = '/';
            stop++;
        }
    }
    char* token = strtok(processPath, " / ");
    while (token != NULL) {
        if (iter == stop) break;
        token = strtok(NULL, " / ");
        iter++;
    }
    *name = token;
}

ArgPos findPositionalFromName(char* argName) {
    
    for (int i = 0; globalArgs.posLength; i++) {
        if (globalArgs.positional[i].argName == argName) return globalArgs.positional[i];
    }
}

int parse(int argc, char** argv) {
    getProcessName(&processName, argv[0]);
    for (int i = 0; i < argc; i++) {
        
        if (argv[i][0] == '-' && !globalArgs.args[i].isBool) {
            bool found = false;
            for (int j = 0; j < globalArgs.flagLength; j++) {
                if (globalArgs.args[j].flag == argv[i] || globalArgs.args[j].longFlag == argv[i]) globalArgs.args[i].value = argv[i+1];
                i++;
            }
        }
        else if (argv[i][0] != '-') {
           if (globalArgs.positional[i].isCommand) {
                ArgPos temp = findPositionalFromName(argv[i]);
                
           }
        }
    }



    // 1. take argc and argv as function args and set the args struct accordingly
    // 2. loop through argv and find matching flags in args.args (the map)
    //      2.5 if no flags match, send a usage error
    //      2.6 if there are positional args, take the current selected positional arg from the positional array and add
    //          those values to the args map
    // 4. loop through args.args (the map) to ensure all required flags have a non-null value
}

void argUsage() {

    printf("Usage: %s ", processName);
    int newLineCount = 0;
    for (int i = 0; i < globalArgs.flagLength; i++) {
        newLineCount++;
        if (newLineCount == 4) {
            printf("\n\t\t");
            newLineCount = 0;
        }
        ArgMap temp = globalArgs.args[i];
        if (temp.flag == NULL) printf("[%s", temp.longFlag);
        else if (temp.longFlag == NULL) printf("[%s", temp.flag);
        else printf("[%s | %s", temp.flag, temp.longFlag);
        if (temp.isBool) printf("] ");
        else printf(" <value>] ");
    }
    printf("<positional args | commands> [<args>]\n\n");

    printf("Flag Arguments:\n");
    for (int i = 0; i < globalArgs.flagLength; i++) {
        printf("\t");
        ArgMap temp = globalArgs.args[i];

        if (temp.longFlag == NULL) printf("%s", temp.flag);
        else if (temp.flag == NULL) printf("%s", temp.longFlag);
        else printf("%s, %s", temp.flag, temp.longFlag);
        if (temp.isBool) printf(" <value>");
        if (temp.required) printf(" (REQUIRED)");
        printf("\tHELP: %s\n", temp.help); 
    }

    printf("\nPositional Arguments:\n");
    for (int i = 0; i < globalArgs.posLength; i++) {
        ArgPos temp = globalArgs.positional[i];
        printf("\t%s", temp.argName);
        for (int i = 0; i < temp.commandArgCount; i++) printf(" <value>");
        if (temp.isCommand && temp.required) printf(" (REQURIED COMMAND)");
        else {
            if (temp.isCommand) printf(" (COMMAND)");
            if (temp.required) printf(" (REQUIRED)");
        }
        printf("\tHELP: %s\n", temp.help);
    }
}









 
