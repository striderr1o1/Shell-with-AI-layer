#include <stdio.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#define INPUT_SIZE 50
#define PATH_MAX 150
char exit_command[50] = "exit\n";

int main() {
    char commandline_input[INPUT_SIZE] = "";
    char path[PATH_MAX];
    while(1){
        if (getcwd(path, sizeof(path)) != NULL){
            printf("%s:~ ", path);
        }
        else{
            perror("getcwd() error");
            break;
        }
        fgets(commandline_input, INPUT_SIZE, stdin);
        //printf("%s\n", commandline_input);
        
        //printf("\n%d", strcmp(exit_command, commandline_input));
        if (strcmp(commandline_input, exit_command) == 0){
            printf("\nBye\n");
            break;
        }


        // parse the command 
        int i = 0;
        char command_string[20] = "";
        while(commandline_input[i] != '\n'){
            command_string[i] = commandline_input[i];
            //printf("%c", command_string[i]);
            i++;
            if(commandline_input[i] == ' ') {
                i++;      
                break;
            }
        }
        
        //command is parsed and stored in command_string

        // extract flag/options
        int number_of_flags = 0;
        char* flag = malloc(3 * sizeof(char));
        if (commandline_input[i] == '-'){
            int j = 0;
            while(commandline_input[i] != ' '){
                flag[j] = commandline_input[i];
                //printf("%c", flag[j]);     
                if (j ==2){
                    flag[j] = '\0';
                }
                j++; i++;
                if(j == 3){
                    break;
                }
            }
            //free(flag);
        }
        else{
            i--;
        }
        i++;
        //extract argument part

        char* argument = malloc(50* sizeof(char));
        if (commandline_input[i] != '\n' && commandline_input[i] != ' ' && commandline_input[i] != '\0'){
            int j = 0;
            while (
                commandline_input[i] !='\n' && commandline_input[i]!= ' ' && commandline_input[i]!= '\0'
                )
            {
                argument[j++] = commandline_input[i++];
    
            }
            argument[j] = '\0';
            //printf(" %s\n", argument);
            //free(argument);
    

        }
                //----
        char cd[] = "cd";
        char pwd[] = "pwd";
        //command_string[strcspn(command_string, "\n")] = '\0';
        if (strcmp(command_string, cd) == 0){
            if (chdir(argument) != 0){
                perror("chdir failed");
            }
        }

        else if (strcmp(command_string, pwd) == 0){
            printf("\n%s\n", path);
        }

        else{
            pid_t pid = fork();

            if(pid < 0){
                perror("process creation failed");
            }
            else if(pid == 0){
                // child process
                if (strcmp(flag, "") == 0){
                    char *argv[] = {command_string, NULL};
                    execvp(argv[0], argv);
                }
                else{
                    char *argv[] = {command_string, flag, NULL};
                    execvp(argv[0], argv);
                }
                //int status = system(commandline_input);
            }
            else{
                //parent process
                wait(NULL);
            }

        }
    }
    return 0;
}
