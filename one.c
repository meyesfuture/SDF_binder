#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>


/*
        max pages = 100
        max row per page = 32
        
        how it works

        1. creating a buffer.
            it takes input from user constanty
            if buffer[0] = '/' ; its a command
                    { we run command processor() --> performs command}
            else ; statement 
                
        2. we categorize the query bw insert select and unknown 
            query_categorizer()
        3. perform_query()
*/


#define max_name_size 100
#define max_email_size 100
#define max_pages 100


struct input_buffer{
    char* buffer;
    size_t buffer_length;
    ssize_t input_length;
};

struct pager{
    int file_descriptor;
    int file_length;
    void pages[max_pages];
};



enum command_status{
        COMMAND_SUCCESS,
        UNKNOWN_COMMAND
};

enum query_prefix_status{
    QUERY_PREFIX_SUCCESS,
    UNKNOWN_QUERY_PREFIX,
    QUERY_SYNTAX_ERROR,
    QUERY_TOO_LONG
};

enum query_type{
    INSERT_QUERY,
    SELECT_QUERY
};



#define size_of_element(struct,element) sizeof(((struct*)0)->element)



struct row{
    uint32_t uid;
    float salary;
    char name[max_name_size + 1];
    char email[max_email_size + 1]; 
};

const uint32_t uid_size = size_of_element(struct row,uid);
const uint32_t name_size = size_of_element(struct row,name);
const uint32_t email_size = size_of_element(struct row,email);
const uint32_t salary_size = size_of_element(struct row,salary);

const uint32_t uid_offset = 0;
const uint32_t name_offset = uid_size + uid_offset;
const uint32_t email_offset = name_size + name_offset;
const uint32_t salary_offset = email_size + email_offset;
const uint32_t row_size = uid_size + name_size + email_size + salary_size;
const uint32_t max_row_per_page = 32;

struct statement{
    enum query_type q_type;
    struct row row_to_be_inserted;
};

struct table{
            uint32_t row_no;
            struct pager main_pager;
};


struct table* db_open(char* file_name);
struct pager* pager_open(char* file_name);
void free_table(struct table* main_table);
void row_stream_output(void* pages,struct row* destt);
void row_stream_input(void* pages,struct row* source);
void* row_slot(struct table* main_table, uint32_t row_num);
enum query_prefix_status insert_query_extractor(struct input_buffer* x, struct row* x_row);
enum query_prefix_status query_categorizer(struct input_buffer* x, struct statement* stt);
void binder_info();
enum command_status command_processor(struct input_buffer* x, struct table* main_table);
void shell_new_line();
struct input_buffer* new_buffer();
void welcome();
void get_buffer(struct input_buffer* x);
void perform_query(struct statement* stt,struct table* main_table);
void sselect(struct table* main_table);
void insert(struct table* main_table, struct row* source);
struct row* new_row();


/*

struct table* newtable(){
            struct table* new_table = NULL;
            new_table = (struct table*)malloc(sizeof(struct table));
            if(new_table == NULL){
                printf("error occured while alloacating memory to table <newtable>\n");
                exit(1);
            }
            new_table->row_no = 0;
            for(int i=0;i<max_pages;i++){
                new_table->pages[i] = NULL;
            }
            return new_table;
} 
*/

struct table* db_open(char* file_name){
        struct pager* main_pager = pager_open(file_name);

        struct table* main_table = (struct table*)malloc(sizeof(struct table));

        if(main_table == NULL){
            printf("error while creating table : db_open() : mallocing the table\n");
            exit(1);
        }
        
        main_table->row_num = main_pager->file_length / row_size ;
        main_table->pager = main_pager ;
        
        return main_table;

}

struct pager* pager_open(char* file_name){
    int fd  = open(file_name, O_RDWR | O_CTEAT | S_IWUSR | S_IRUSR);
    if(fd == -1){
        printf("error occured while open file using pager : pager_open()\n");
        exit(1);
    }
    struct pager* main_pager = NULL;
    main_pager = (struct pager*)malloc(sizeof(struct pager));
    if(main_pager == NULL){
        printf("error occured while creating pager: pager_open()\n");
        exit(1);
    }
    int length = lseek(fd,0,SEEK_END);
    main_pager->file_descriptor = fd;
    main_pager->file_length = length;
    for(int i=0;i<max_pages;i++){
                main_pager->pages[i] = NULL;
            }

    return main_pager;

}

struct row* new_row(){
    struct row* r1 = NULL;
    r1 = (struct row*)malloc(sizeof(struct row));
    if(r1 == NULL){
        printf("error while generating new row\n");
        exit(1);
    }
    return r1;
}

void free_table(struct table* main_table){
            for(int i=0;i<main_table->row_no;i++){
                main_table->pages[i] = NULL;
            }
            free(main_table);
}

void row_stream_output(void* pages,struct row* destt){
            memcpy(&(destt->uid),pages + uid_offset,uid_size);
            memcpy(&(destt->name),pages + name_offset,name_size);
            memcpy(&(destt->email),pages + email_offset,email_size);
            memcpy(&(destt->salary),pages + salary_offset,salary_size);
            
}

void row_stream_input(void* pages,struct row* source){
            memcpy(pages + uid_offset, &(source->uid),uid_size);
            memcpy(pages + name_offset, &(source->name),name_size);
            memcpy(pages + email_offset, &(source->email),email_size);
            memcpy(pages + salary_offset, &(source->salary),salary_size);

}

void* row_slot(struct table* main_table,uint32_t row_num){
    uint32_t page_no = row_num / max_row_per_page;
    void* page = main_table->pages[page_no];
    if(page == NULL){
        page = malloc(row_size * max_row_per_page);
        main_table->pages[page_no] = page;
    } 
    uint32_t row_offset = row_num % max_row_per_page;
    uint32_t byte_offset = row_offset * row_size;
    return page + byte_offset;
}


void insert(struct table* main_table, struct row* source){
    if(main_table->row_no >= max_row_per_page * max_pages){
        printf("table is full\n");
        return ;
    }
    row_stream_input(row_slot(main_table,main_table->row_no),source);
    main_table->row_no += 1;
    printf("row inserted, total_rows = %d\n",main_table->row_no);
    
  

}

void show_row(struct row* line){
    printf("%d %s %s %.2f\n",line->uid,line->name,line->email,line->salary);
}

void sselect(struct table* main_table){
    if(main_table->row_no <= 0){
        printf("table is empty\n");
        return ;
    }
    
    struct row temp_row;
    for(uint32_t i=0;i<main_table->row_no;i++){
         row_stream_output(row_slot(main_table,i),&temp_row);
         show_row(&temp_row);
    }
    
    printf("all rows shown\n");
}

enum query_prefix_status insert_query_extractor(struct input_buffer* x, struct row* x_row){

    struct row* temp_row = new_row();


    int items_read = sscanf(x->buffer,"insert %d %s %s %1f",&(temp_row->uid),(temp_row->name),(temp_row->email),&(temp_row->salary));
    if(items_read < 4){
        printf("unable to read items from insert query\n");
        return QUERY_SYNTAX_ERROR;
    }

    char* c_query = strtok(x->buffer," ");
    char* c_uid = strtok(NULL," ");
    char* c_name = strtok(NULL," ");
    char* c_email = strtok(NULL," ");
    char* c_salary = strtok(NULL," ");

    if(c_uid == NULL || c_name == NULL || c_email == NULL || c_salary == NULL){
        return QUERY_SYNTAX_ERROR;
    }

    if(strlen(c_name) > max_name_size || strlen(c_email) > max_email_size){
        return QUERY_TOO_LONG;
    }
    x_row->uid = atoi(c_uid);
    x_row->salary = atof(c_salary);
    strcpy(x_row->name,c_name);
    strcpy(x_row->email,c_email);

    return QUERY_PREFIX_SUCCESS;
}

/*
enum query_prefix_status insert_query_extractor(struct input_buffer* x, struct row* x_row){
    
    int items_read = sscanf(x->buffer,"insert %d %s %s %1f",&(x_row->uid),(x_row->name),(x_row->email),&(x_row->salary));
    if(items_read < 4){
        printf("unable to read items from insert query\n");
        return QUERY_SYNTAX_ERROR;
    }
    printf("items read in insert_query_extractor\n");
   
    return QUERY_PREFIX_SUCCESS;

} */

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

enum command_status command_processor(struct input_buffer* x, struct table* main_table){
        if(strcmp(x->buffer,"/exit") == 0){
            printf("Program terminated\n");
            free_table(main_table);
            exit(0);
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
    return temp;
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
    x->input_length = bytes_read - 1;   
    x->buffer[x->input_length] = 0;
}

void perform_query(struct statement* stt,struct table* main_table){
    if(stt->q_type == INSERT_QUERY){
        insert(main_table,&(stt->row_to_be_inserted));
    }
    else if(stt->q_type == SELECT_QUERY){
        sselect(main_table);
    }
    else{
        printf("wtf\n");
    }
}

int main(void){
    welcome();
    struct table* main_table = newtable();
    struct input_buffer* main_buffer = new_buffer();
    while(1){
        shell_new_line();
        get_buffer(main_buffer);
        if(main_buffer->buffer[0] == '/'){
            if(command_processor(main_buffer,main_table) == UNKNOWN_COMMAND){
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

            case (QUERY_TOO_LONG):
                printf("query size exceeded\n");
                continue;

            case (UNKNOWN_QUERY_PREFIX):
                printf("bad query amn\n");
                continue;

            default:
                continue;
        }

        perform_query(&stt,main_table);




    }
    return 0;
}
