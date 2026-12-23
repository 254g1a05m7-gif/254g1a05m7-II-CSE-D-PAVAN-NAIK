#include <stdio.h>
#include <dirent.h>
#include <string.h>

int main()
{
    DIR *d;
    struct dirent *dir;
    FILE *src, *dest;
    char ch, filename[100], word[50], line[200];

    int choice;

    printf("\n1. ls");
    printf("\n2. cp");
    printf("\n3. grep");
    printf("\n4. touch");
    printf("\n5. cat");

    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            d = opendir(".");
            if(d)
            {
                while((dir = readdir(d)) != NULL)
                {
                    printf("%s\n", dir->d_name);
                }
                closedir(d);
            }
            break;

        case 2:
            printf("Enter source file: ");
            scanf("%s", filename);

            src = fopen(filename, "r");

            if(src == NULL)
            {
                printf("File not found");
                break;
            }

            printf("Enter destination file: ");
            scanf("%s", filename);

            dest = fopen(filename, "w");

            while((ch = fgetc(src)) != EOF)
            {
                fputc(ch, dest);
            }

            fclose(src);
            fclose(dest);

            printf("File copied successfully");
            break;

        case 3:
            printf("Enter filename: ");
            scanf("%s", filename);

            printf("Enter word to search: ");
            scanf("%s", word);

            src = fopen(filename, "r");

            if(src == NULL)
            {
                printf("File not found");
                break;
            }

            while(fgets(line, sizeof(line), src))
            {
                if(strstr(line, word))
                {
                    printf("%s", line);
                }
            }

            fclose(src);
            break;

        case 4:
            printf("Enter filename: ");
            scanf("%s", filename);

            dest = fopen(filename, "w");

            if(dest != NULL)
            {
                fclose(dest);
                printf("File created successfully");
            }
            break;

        case 5:
            printf("Enter filename: ");
            scanf("%s", filename);

            src = fopen(filename, "r");

            if(src == NULL)
            {
                printf("File not found");
                break;
            }

            while((ch = fgetc(src)) != EOF)
            {
                printf("%c", ch);
            }

            fclose(src);
            break;

        default:
            printf("Invalid choice");
    }

    return 0;
}