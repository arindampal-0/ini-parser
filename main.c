#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char* argv[])
{
    printf("State Machine String Parser!\n");

    char* input_file_content = 
    "; last modified 1 April 2001 by John Doe\n"
    "[owner]\n"
    "name = John Doe\n"
    "organization = Acme Widgets Inc.\n"
    "\n"
    "[database]\n"
    "; use IP address in case network name resolution is not working\n"
    "server = 192.0.2.62\n"
    "port = 143\n"
    "file = \"payroll.dat\"\n";

    printf("=== INPUT FILE ===\n");
    printf("%s\n", input_file_content);
    printf("=== PARSED FILE ===\n");

    int state = 0;
    // 0: for reading new line
    // 1: comment state
    // 2: section start
    // 3: section end
    // 4: key start
    // 5: key end
    // 6: value start

    char section_name[1024];
    section_name[0] = 0;
    char key_name[1024];
    key_name[0] = 0;
    char value[1024];
    value[0] = 0;
    int value_started = 0;

    char* ch;
    for(ch = input_file_content; *ch != 0; ch++)
    {
        // Check for what contains the new line
        if (state == 0)
        {
            // Check if line is comment
            if (*ch == ';')
            {
                state = 1;
            }
            // Check if line is a section
            else if (*ch == '[')
            {
                // New section
                state = 2;
                section_name[0] = 0;
            }
            // Key if a alphabet
            else if (isalpha(*ch))
            {
                state = 4;
                key_name[0] = *ch;
                key_name[1] = 0;
            }
        }
        // Read and ignore comment
        else if (state == 1)
        {
            // Comment end, go back to reading new line
            if (*ch == '\n')
            {
                state = 0;
            }
        }
        // Start reading section name
        else if (state == 2)
        {
            // Invalid section
            if (*ch == '\n')
            {
                section_name[0] = 0;
            }
            // Check for section end
            else if (*ch == ']')
            {
                state = 3;
            }
            // Append next character to the section_name
            else 
            {
                strncat(section_name, ch, 1);
            }
        }
        // End reading section name
        else if (state == 3)
        {
            // Go back to reading new line
            if (*ch == '\n')
            {
                state = 0;
            }
        }
        // Key start
        else if (state == 4)
        {
            // Invalid Key
            if (*ch == '\n')
            {
                key_name[0] = 0;
                state = 0;
            }
            // End of key
            else if (*ch == ' ' || *ch == '\t')
            {
                state = 5;
            }
            // Append character to key_name
            else
            {
                strncat(key_name, ch, 1);
            }
        }
        // Key end
        else if (state == 5)
        {
            // Invalid Key value pair
            if (*ch == '\n')
            {
                key_name[0] = 0;
                state = 0;
            }
            // Invalid key
            else if (isalpha(*ch))
            {
                key_name[0] = 0;
                state = 0;
            }
            // Start of value
            else if (*ch == '=')
            {
                value[0] = 0;
                value_started = 0;
                state = 6;
            }
        }
        // Value start
        else if (state == 6)
        {
            // Strip pre spaces, appending first character
            if (value_started == 0)
            {
                // if (isalnum(*ch))
                if (*ch != ' ' && *ch != '\t')
                {
                    strncat(value, ch, 1);
                    value_started = 1;
                }
            }
            // Pre spaces stripped
            else
            {
                // End value
                if (*ch == '\n')
                {
                    // Strip extra spaces from right-side
                    unsigned int value_len = strnlen(value, 1024);
                    char* value_ch;
                    for (value_ch = &value[value_len - 1]; *value_ch == ' '; --value_ch);
                    value_ch[1] = 0;

                    // Print the keyvalue pair
                    if (strnlen(section_name, 1024) != 0)
                    {
                        printf("%s/%s = %s\n", section_name, key_name, value);
                    }
                    else 
                    {
                        printf("%s = %s\n", key_name, value);
                    }

                    state = 0;
                }
                else
                {
                    strncat(value, ch, 1);
                }
            }
        }
    }
    
    return 0;
}