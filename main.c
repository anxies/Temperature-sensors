#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

int openHwmon(DIR *dir, char **buf)
{

    __int16_t size = 0;
    struct dirent *de;
    if (dir == NULL)
    {
        fputs("Cannot open dir", stdout);
        return 0;
    }

    while (de = readdir(dir))
    {
        if (strcmp(de->d_name, ".") != 0 && strcmp(de->d_name, "..") != 0)
        {
            buf[size] = malloc(strlen(de->d_name) + 1);
            strcpy(buf[size], de->d_name);
            size += 1;
        }
    }
    closedir(dir);

    return size;
}

int main(int argc, char *argv[])
{

    struct dirent *de;
    char path[256] = "/sys/class/hwmon";
    DIR *dir = opendir(path);
    char *buf[256];
    __int16_t size = 0;

    FILE *file;

    size = openHwmon(dir, buf);
    int wsize = size - 1;
    char hwmons[2][1000];
    
    int count = 0;
    while (wsize > -1)
    {
        char pbuf[1000];

        snprintf(pbuf, sizeof(pbuf), "%s/%s", path, buf[wsize]);
        dir = opendir(pbuf);

        while (de = readdir(dir))
        {
            if (de->d_type == 8 && strcmp(de->d_name, "name") == 0)
            {
                char pbuf2[1000];
                char name[20];
                strcpy(pbuf2, pbuf);
                int check = snprintf(pbuf, 1000, "%s/%s", pbuf2, de->d_name);
                file = fopen(pbuf, "r");

                while (fgets(name, sizeof(name), file) != NULL)
                {
                    if (strcmp(name, "amdgpu\n") == 0 || strcmp(name, "k10temp\n") == 0)
                    {
                        name[strlen(name) - 1] = '\0';
                        check = snprintf(hwmons[count], 1000, "%s:%s", pbuf, name);
                        count++;
                    }
                };
                fclose(file);
            }
        }
        wsize--;
        closedir(dir);
    }

    char temperature[100];
    int tempC;
    for (int i = 0; i < sizeof(hwmons) / sizeof(*hwmons); i++)
    {
        printf("%s ", hwmons[i]);
        char *scr = strrchr(hwmons[i], '/');
        *scr = '\0';
    
        strcat(hwmons[i], "/temp1_input");
        file = fopen(hwmons[i], "r");
        while (fgets(temperature, sizeof(temperature), file) != NULL)
        {
            tempC = atoi(temperature) / 1000;
            printf("tempC %dC\n", tempC);
        }
        fclose(file);
    }

    for (int i = 0; i < size; i++)
    {
        free(buf[i]);
    }
    return 0;
}