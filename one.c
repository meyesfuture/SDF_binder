#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define name_size 100
#define email_size 100

struct input_buffer{
    char* buffer;
    size_t buffer_length;
    ssize_t input_length;
};

struct row{
    uint32_t uid;
    char name[name_size];
    char email[email_size]; 
    float salary;
};



enum command_status{
        COMMAND_SUCCESS,
        UNKNOWN_COMMAND
};

enum query_prefix_status{
    QUERY_PREFIX_SUCCESS,
    UNKNOWN_QUERY_PREFIX,
    QUERY_SYNTAX_ERROR
};

enum query_type{
    INSERT_QUERY,
    SELECT_QUERY
};

struct statement{
    enum query_type q_type;
    struct row row_to_be_inserted;
};

enum query_prefix_status insert_query_extractor(struct input_buffer* x, struct row* x_row){
    int items_read = sscanf(x->buffer,"insert %d %s %s %1f",&(x_row->uid),&(x_row->name),&(x_row->email),&(x_row->salary));
    if(items_read < 4){
        printf("unable to read items from insert query\n");
        return QUERY_SYNTAX_ERROR;
    }
    printf("items read in insert_query_extractor\n");
    return QUERY_PREFIX_SUCCESS;

}

enum query_prefix_status query_categorizer(struct input_buffer* x, struct statement* stt){
    if(strncmp(x->buffer,"insert",6) == 0){
        stt->q_type = INSERT_QUERY;
         return insert_query_extractor(x,&(stt->row_to_be_inserted));
       
    }
    else if(strncmp(x->buffer,"select",6) == 0){
        stt->q_type = SELECT_QUERY;
        return QUERY_PREFIX_SUCCESS;
    }
    return  UNKNOWN_QUERY_PREFIX;
}

void binder_info(){
    printf("This is a simple databse made by Rancid Oxygen\n coz he was bored and thought, you kow what, lets do it.\nits called SDF binder where SDF stands for Super Duper Fast\n");
}

enum command_status command_processor(struct input_buffer* x){
        if(strcmp(x->buffer,"/exit") == 0){
            printf("Program terminated\n");
            exit(1);
        }
        else if(strcmp(x->buffer,"/info") == 0){
            binder_info();
            return COMMAND_SUCCESS;
        }
        else{
            return UNKNOWN_COMMAND;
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
            if(command_processor(main_buffer) == UNKNOWN_COMMAND){
                printf("cammand -%s- not recoqnised internally\n",main_buffer->buffer);
            }
            continue;
        }

    struct statement stt;
        switch(query_categorizer(main_buffer,&stt)){
            case (QUERY_PREFIX_SUCCESS):
                printf("yeah, query was correct\n");
                break;
            case (QUERY_SYNTAX_ERROR):
                printf("syntax error\n");
                continue;

            case (UNKNOWN_QUERY_PREFIX):
                printf("bad query amn\n");
                continue;

            default:
                continue;
        }

        printf("performing the instruction.....\n");






    }
    return 0;
}
