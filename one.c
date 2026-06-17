#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct input_buffer{
    char* buffer;
    size_t buffer_length;
    ssize_t input_length;
};

enum command_result{
        QUERY_SUCCESS,
        UNKNOWN_QUERY
};

enum query{
    select_query,
    insert_query
};

enum query_state{
    valid_query,
    invalid_query
};


enum query_state query_indentify(struct input_buffer* x, enum query* query){
    if(strncmp(x->buffer,"insert",6) == 0){
        *(query) = insert_query;
        return valid_query;
    }
    else if(strncmp(x->buffer,"select",6) == 0){
        *(query) = select_query;
        return valid_query;
    }
    return invalid_query;
}


void binder_info(){
    printf("This is a simple databse made by\nBhavishya coz he was bored and thought, you kow what, lets do it.\nits called SDF binder where SDF stands for Super Duper Fast\n");
} 

enum command_result command_validity(struct input_buffer* x){
        if(strcmp(x->buffer,"/exit") == 0){
            printf("Program terminated\n");
            exit(1);
        }
        else if(strcmp(x->buffer,"/info") == 0){
            binder_info();
            return QUERY_SUCCESS;
        }
        else{
            return UNKNOWN_QUERY;
        }
}

void shell_new_line(){
    printf("SDF>> ");
}

struct input_buffer* new_buffer(){
    struct input_buffer* temp = NULL;
    temp = (struct input_buffer*)malloc(sizeof(struct input_buffer));
    if(temp == NULL){
        printf("failed to allocate memory to new input_buffer {fxn -> new_buffer}\n");
    }
    temp->buffer = NULL;
    temp->buffer_length = 0;
    temp->input_length = 0;
}

void welcome(){
    printf("----------------------------welcome----------------------\n");
}

void get_buffer(struct input_buffer* x){
    ssize_t bytes_read = getline(&(x->buffer) , &(x->buffer_length) , stdin );

    if(bytes_read <= 0){
        printf("error occured while  reading buffer {fxn -> get_buffer}\n");
        exit(1);
    }
    x->input_length = bytes_read - 1;   // all I wanna know is how why did these two lines happen ?
    x->buffer[x->input_length] = 0;
}

int main(int argc, char* argv[]){
    welcome();
    struct input_buffer* main_buffer = new_buffer();
    while(1){
        shell_new_line();
        get_buffer(main_buffer);
        if(main_buffer->buffer[0] == '/'){
            if(command_validity(main_buffer) == UNKNOWN_QUERY){
                printf("cammand -%s- not recoqnised internally\n",main_buffer->buffer);
            }
            continue;
        }

         enum query prefix;
    if(query_indentify(main_buffer,&prefix) == valid_query){
        printf("valid uery dude, now am gonna do it\n");
    }
    else{
        printf("bad qery man, pls try again or something -- %s\n",main_buffer->buffer);
    }
     

    }
    return 0;
}