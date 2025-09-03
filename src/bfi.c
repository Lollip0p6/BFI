#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "stack.h"

void print_help() {
    printf("bfi - Brainfuck Interpreter\n\n");
    printf("USAGE:\n");
    printf("    bfi <command> [arguments]\n\n");
    printf("COMMANDS:\n");
    printf("    run <file>      Execute a Brainfuck source file\n");
    printf("    version         Display version information\n");
    printf("    help            Show this help message\n\n");
    printf("EXAMPLES:\n");
    printf("    bfi run hello.bf        # Execute hello.bf\n");
    printf("    bfi version             # Show interpreter version\n");
}

int main(int argc, char *argv[]){

    if(argc < 2 || argc > 3){
        print_help();
        return 0;
    }

    if(strcmp(argv[1], "run") == 0){
        // Continue
    } else if(strcmp(argv[1], "version") == 0 || strcmp(argv[1], "-v") == 0) {
        printf("bfi - Brainfuck Interpreter\n");
        printf("v 1.0.0\n");
        return 0;
    } else if(strcmp(argv[1], "help") == 0 || strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0 ){
        print_help();
        return 0;
    } else {
        printf("bfi: unknown command '%s'\n\n", argv[1]);
        printf("Try 'bfi help' for available commands.\n");
        return 1;
    }

    FILE *fp = fopen(argv[2], "r");
    if(fp == NULL){
        printf("Error: could not open file\n");
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char *buffer = malloc(size);
    fread(buffer, 1, size, fp);
    fclose(fp);

    struct List *cell = init();
    struct Stack *loop = NULL;

    int loop_counter = 0;
    int end_loop_search = 0;


    for(int i=0; i<size; i++){
        if(end_loop_search == 1){
            if(buffer[i] == '[') loop_counter++;
            if(buffer[i] == ']') loop_counter--;
            if(loop_counter == -1){
                end_loop_search = 0;
                loop_counter = 0;
            }
            continue;
        }
        if(buffer[i] == '+'){
            cell->value += 1;
        } else if(buffer[i] == '-'){
            cell->value -= 1;
        } else if(buffer[i] == '<'){
            cell = getPrev(cell);
        } else if(buffer[i] == '>'){
            cell = getNext(cell);
        } else if(buffer[i] == '['){
            if(loop == NULL || loop->value != i) loop = push(loop, i);
            if(cell->value == 0){
                loop = pop(loop);
                end_loop_search = 1;
            }
        } else if(buffer[i] == ']'){
            i = loop->value - 1;
        } else if(buffer[i] == '.'){
            printf("%c", (char)cell->value);
        } else if(buffer[i] == ','){
            char inp = getchar();
            cell->value = inp;
        }
    }

    freeStack(loop);
    freeList(cell);

    return 0;
}


