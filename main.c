#include <stdio.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <curl/curl.h>
#define INPUT_SIZE 50
#define PATH_MAX 150
char exit_command[50] = "exit\n";

char* ai_function(const char *question);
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
        char* response = ai_function(commandline_input);
        printf("%s", response);
        //printf("\n%d", strcmp(exit_command, commandline_input));
        if (strcmp(response, exit_command) == 0){
            printf("\nBye\n");
            break;
        }
//        char* text = ai_function();


        // parse the command 
        int i = 0;
        char command_string[20] = "";
        while(response[i] != '\n'){
            command_string[i] = response[i];
            //printf("%c", command_string[i]);
            i++;
            if(response[i] == ' ') {
                i++;      
                break;
            }
        }
        
        //command is parsed and stored in command_string

        // extract flag/options
        int number_of_flags = 0;
        char* flag = malloc(3 * sizeof(char));
        if (response[i] == '-'){
            int j = 0;
            while(response[i] != ' '){
                flag[j] = response[i];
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
        if (response[i] != '\n' && response[i] != ' ' && response[i] != '\0'){
            int j = 0;
            while (
                response[i] !='\n' && response[i]!= ' ' && response[i]!= '\0'
                )
            {
                argument[j++] = response[i++];
    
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

struct Memory {
    char *data;
    size_t size;
};

static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t total = size * nmemb;
    struct Memory *mem = userp;
    char *tmp = realloc(mem->data, mem->size + total + 1);
    if (tmp == NULL) {
        return 0;
    }
    mem->data = tmp;
    memcpy(mem->data + mem->size, contents, total);
    mem->size += total;
    mem->data[mem->size] = '\0';
    return total;
}

static void json_escape(const char *src, char *dst, size_t dst_size) {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0' && j + 2 < dst_size; i++) {
        unsigned char c = (unsigned char)src[i];
        if (c == '"' || c == '\\') {
            dst[j++] = '\\';
            dst[j++] = (char)c;
        } else if (c == '\n') {
            dst[j++] = '\\';
            dst[j++] = 'n';
        } else if (c == '\r') {
            dst[j++] = '\\';
            dst[j++] = 'r';
        } else if (c == '\t') {
            dst[j++] = '\\';
            dst[j++] = 't';
        } else {
            dst[j++] = (char)c;
        }
    }
    dst[j] = '\0';
}

static char *extract_message_content(const char *json) {
    const char *message = strstr(json, "\"message\"");
    if (message == NULL) {
        return NULL;
    }

    const char *content_key = strstr(message, "\"content\"");
    if (content_key == NULL) {
        return NULL;
    }

    const char *p = strchr(content_key, ':');
    if (p == NULL) {
        return NULL;
    }
    p++;
    while (*p == ' ' || *p == '\n' || *p == '\t') {
        p++;
    }
    if (*p != '"') {
        return NULL;
    }
    p++;

    size_t cap = strlen(p) + 1;
    char *out = malloc(cap);
    if (out == NULL) {
        return NULL;
    }

    size_t j = 0;
    while (*p != '\0' && *p != '"') {
        if (*p == '\\' && p[1] != '\0') {
            p++;
            if (*p == 'n') {
                out[j++] = '\n';
            } else if (*p == 'r') {
                out[j++] = '\r';

            } else if (*p == 't') {
                out[j++] = '\t';
            } else {
                out[j++] = *p;
            }
        } else {
            out[j++] = *p;
        }
        p++;
    }
    out[j] = '\0';
    return out;
}

static char *extract_command_string(const char *json) {
    const char *key = strstr(json, "\"command\"");
    if (key == NULL) {
        return NULL;
    }

    const char *p = strchr(key, ':');
    if (p == NULL) {
        return NULL;
    }
    p++;
    while (*p == ' ' || *p == '\n' || *p == '\t') {
        p++;
    }
    if (*p != '"') {
        return NULL;
    }
    p++;

    size_t cap = strlen(p) + 2;
    char *command = malloc(cap);
    if (command == NULL) {
        return NULL;
    }

    size_t j = 0;
    while (*p != '\0' && *p != '"') {
        if (*p == '\\' && p[1] != '\0') {
            p++;
            command[j++] = *p;
        } else {
            command[j++] = *p;
        }
        p++;
    }
    command[j++] = '\n';
    command[j] = '\0';
    return command;
}

static char *load_api_key(void) {
    const char *env_key = getenv("GROQ_API_KEY");
    if (env_key != NULL && env_key[0] != '\0') {
        return strdup(env_key);
    }

    FILE *file = fopen(".groq_api_key", "r");
    if (file == NULL) {
        return NULL;
    }

    char key[256];
    if (fgets(key, sizeof(key), file) == NULL) {
        fclose(file);
        return NULL;
    }
    fclose(file);
    key[strcspn(key, "\r\n")] = '\0';
    if (key[0] == '\0') {
        return NULL;
    }
    return strdup(key);
}

char* ai_function(const char *question) {
    char *api_key = load_api_key();
    if (api_key == NULL) {
        fprintf(stderr, "GROQ_API_KEY is not set\n");
        return NULL;
    }

    char cleaned_question[INPUT_SIZE];
    snprintf(cleaned_question, sizeof(cleaned_question), "%s", question);
    cleaned_question[strcspn(cleaned_question, "\n")] = '\0';

    char escaped_question[INPUT_SIZE * 2];
    json_escape(cleaned_question, escaped_question, sizeof(escaped_question));

    char json_body[2048];
    snprintf(json_body, sizeof(json_body),
        "{"
        "\"model\":\"openai/gpt-oss-20b\","
        "\"messages\":["
            "{\"role\":\"system\",\"content\":\"\"},"
            "{\"role\":\"user\",\"content\":\"%s\"}"
        "],"
        "\"response_format\":{"
            "\"type\":\"json_schema\","
            "\"json_schema\":{"
                "\"name\":\"shell_assistant\","
                "\"strict\":true,"
                "\"schema\":{"
                    "\"type\":\"object\","
                    "\"properties\":{"
                        "\"command\":{\"type\":\"string\"}"
                    "},"
                    "\"required\":[\"command\"],"
                    "\"additionalProperties\":false"
                "}"
            "}"
        "}"
        "}",
        escaped_question);

    CURL *curl;
    CURLcode res;
    struct Memory response = {0};
    char *extracted = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        struct curl_slist *headers = NULL;
        char auth_header[512];
        snprintf(auth_header, sizeof(auth_header), "Authorization: Bearer %s", api_key);

        headers = curl_slist_append(headers, "Content-Type: application/json");
        headers = curl_slist_append(headers, auth_header);

        curl_easy_setopt(curl, CURLOPT_URL, "https://api.groq.com/openai/v1/chat/completions");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_body);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        res = curl_easy_perform(curl);
        if (res == CURLE_OK && response.data != NULL) {
            char *content = extract_message_content(response.data);
            if (content == NULL) {
                fprintf(stderr, "Could not extract model content from API response\n");
                fprintf(stderr, "%s\n", response.data);
            } else {
                extracted = extract_command_string(content);
                free(content);
                if (extracted == NULL) {
                    fprintf(stderr, "Could not extract command string from model output\n");
                }
            }
        } else {
            fprintf(stderr, "curl error: %s\n", curl_easy_strerror(res));
        }

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }

    free(response.data);
    free(api_key);
    curl_global_cleanup();
    return extracted;
}