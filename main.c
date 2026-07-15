#include <stdio.h>

#define CLR_RESET "\033[0m"
#define BG_WHITE  "\033[47m"

typedef enum tabletype_t {
  INT_T = 0,
  STR_T,
} tabletype_t;

typedef struct table_t {
  size_t num_columns;
  char** labels;
  tabletype_t* types;
} table_t;

void print_table(const table_t* table) {
  const char* sep = " | ";
  // print each label, separated by " | "
  for(int i = 0; i < table->num_columns; i++) {
    if (i == table->num_columns - 1) {
      printf("%s", table->labels[i]);
    } else {
      printf("%s%s", table->labels[i], sep);
    }
  }
  printf("\n");

  // print each type on a new line, separated by " | "
  for(int i = 0; i<table->num_columns; i++){
    if(table->types[i] == INT_T){
      printf("Int");
    } else if(table->types[i] == STR_T){
      printf("Str");
    }

    if (i < table->num_columns - 1) {
      printf(sep);
    }
  }
}

#define NUM_COLS 4
int main() {
  char* data[NUM_COLS] = { "PID", "Username", "%CPU", "%MEM" };
  tabletype_t types[NUM_COLS] = { INT_T, STR_T, INT_T, INT_T };
  const table_t myTable = { NUM_COLS, data, types };
  // print it:
  print_table(&myTable);

  // *** print this:
  // right: PID | Username | %CPU | %MEM
  // wrong: PID | Username | %CPU | %MEM | 
  // INT | STR | INT | INT

  // clear buf...
  printf("\n");
  return 0;
}