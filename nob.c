#define NOB_IMPLEMENTATION
#include "src/nob.h"

void make_folders(void) {
  Nob_Cmd cmd = {0};
  nob_cmd_append(&cmd, "mkdir", "build");
  nob_cmd_run(&cmd);
}

int build_example(char* name) {
  Nob_Cmd cmd = {0};
  char binary_path[255] = "build/";
  char source_path[255] = "src/examples/";
  
  strcat(binary_path, name);
  strcat(source_path, name);
  strcat(source_path, ".c");
  
  nob_cmd_append(&cmd, "gcc", "-Wall", "-Wextra");
  nob_cmd_append(&cmd, "-o", binary_path);
  nob_cmd_append(&cmd, source_path);

  if (!nob_cmd_run(&cmd)) return 1;
  
  return 0;
}

int main(int argc, char **argv){
  NOB_GO_REBUILD_URSELF(argc, argv);

  make_folders();
  
  char* examples[] = {
    "roguelike",
    "tetris",
  };
  size_t num_examples = sizeof(examples) / sizeof(examples[0]);
  
  int return_val = 0;

  for (size_t i = 0; i < num_examples; ++i) {
    return_val = return_val + build_example(examples[i]);
  }

  if (return_val != 0) return 1;

  return 0;
}
