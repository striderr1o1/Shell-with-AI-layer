#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define INPUT_SIZE 50

char exit_command[50] = "exit\n";

int main() {
    char commandline_input[INPUT_SIZE] = "";
    while(1){
        printf("\nyour-shell> ");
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
            printf("%c", command_string[i]);
            i++;
            if(commandline_input[i] == ' ') {
                i++;      
                break;
            }
        }
        //command is parsed and stored in command_string

        // extract flag/options
        int number_of_flags = 0;
        //while(commandline_input[i] != ' '){
        //    if (commandline_input[i] == '-'){
        //        number_of_flags++;
        //        // iterate till next whitespace and store the flag letter in a string
        //        char *str = malloc(3 * sizeof(char));
        //        int j = 0;
        //        while(j <= 3){
        //            str[j] = commandline_input[i];
        //            printf("%c", str[j]);
        //            i++;
        //            j++;
        //        }
        //       //printf("%s", str); 
        //    }
        //    i++;
        //}
        char* flag = malloc(3 * sizeof(char));
        if (commandline_input[i] == '-'){
            int j = 0;
            while(commandline_input[i] != ' '){
                flag[j] = commandline_input[i];
                //printf("%i", flag[j]);     
                j++; i++;
                if(j == 3){
                    break;
                }
            }
        }
    }
    return 0;
}
