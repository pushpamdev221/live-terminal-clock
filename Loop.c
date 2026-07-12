#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>

#define TIME_BUFFER_SIZE 50
#define DATE_BUFFER_SIZE 100

/* Function Prototypes */
void get_current_time(char *buffer, int format);
void get_current_date(char *buffer);
int choose_time_format(void);
void clear_screen(void);

int main(void)
{
    char time_buffer[TIME_BUFFER_SIZE];
    char date_buffer[DATE_BUFFER_SIZE];

    int format = choose_time_format();

    /* Default to 12-hour format if input is invalid */
    if (format != 1 && format != 2)
    {
        format = 2;
    }

    while (1)
    {
        get_current_time(time_buffer, format);
        get_current_date(date_buffer);

        clear_screen();

        printf("==============================\n");
        printf("       DIGITAL CLOCK\n");
        printf("==============================\n");
        printf(" Time : %s\n", time_buffer);
        printf(" Date : %s\n", date_buffer);
        printf("==============================\n");

        sleep(1);
    }

    return 0;
}

/* Clears the terminal screen */
void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Takes user's preferred time format */
int choose_time_format(void)
{
    int format;

    printf("Choose Time Format\n");
    printf("------------------\n");
    printf("1. 24-Hour Format\n");
    printf("2. 12-Hour Format (Default)\n");
    printf("Enter your choice (1/2): ");

    scanf("%d", &format);

    return format;
}

/* Fills the date buffer */
void get_current_date(char *buffer)
+{
    time_t raw_time;
    struct tm *current_time;

    time(&raw_time);
    current_time = localtime(&raw_time);

    strftime(buffer, DATE_BUFFER_SIZE, "%A %B %d %Y", current_time);
}

/* Fills the time buffer */
void get_current_time(char *buffer, int format)
{
    time_t raw_time;
    struct tm *current_time;

    time(&raw_time);
    current_time = localtime(&raw_time);

    if (format == 1)
    {
        strftime(buffer, TIME_BUFFER_SIZE, "%H:%M:%S", current_time);
    }
    else
    {
        strftime(buffer, TIME_BUFFER_SIZE, "%I:%M:%S %p", current_time);
    }
}