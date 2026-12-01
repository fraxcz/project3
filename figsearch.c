#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define OPTIONS_LEN 4

typedef struct Image
{
    int r;
    int c;
    int** map;
} Image;

typedef struct Line
{
    int x_start;
    int y_start;
    int x_end;
    int y_end;
    int len;
} Line;

typedef enum eOptions
{
    TEST = 0,
    HLINE,
    VLINE,
    SQUARE,
    ERROR
} eOptions;

const char* sOptions[OPTIONS_LEN] = {"test", "hline", "vline", "square"};

void show_help();

//Image alloc
Image* create_image(int r, int c);
Image* load_image(char* path_to_file);
void free_image(Image* img);
void print_image(Image* img);

//functions

void switch_lines(Line* l1, Line* l2);
void longest_HLine(Image* img);


int main(int argc, char** argv)
{
    if(argc == 1)
    {
        fprintf(stdout, "This progam will find things in bitmap image. Use --help to get help.\n");
        return 0;
    }

    if(strcmp(argv[1], "--help") == 0) 
    {
        show_help();
        return 0;
    }

    eOptions selectedOption = ERROR;

    for(int i = 0; i < OPTIONS_LEN; i++)
    {
        if(strcmp(sOptions[i], argv[1]) == 0)
        {
            selectedOption = i;
            break;
        }
    }

    Image *img = load_image(argv[2]);
    print_image(img);
    free_image(img);
    img = NULL;
    return 0;
}

void show_help()
{
    fprintf(stdout, "This is your help.\n");
}

Image* create_image(int r, int c)
{
    Image* img = malloc(sizeof(Image));

    if(img == NULL)
        return NULL;

    img->r = 0;
    img->c = c;
    
    img->map = malloc(sizeof(int*) * r);

    for(int i = 0; i < r; i++)
    {
        img->map[i] = malloc(sizeof(int) * c);

        if(img->map[i] == NULL) //if we can't allocate columns, we free columns that were allocated succesfully, then return NULL
        {
            for(int j = 0; j < img->r; j++)
            {
                free(img->map[j]);
            }
            free(img);
            return NULL;
        }

        img->r += 1;
    }
    return img;
}

void free_image(Image *img)
{
    if(img == NULL)
    {
        return;
    }

    if(img->map == NULL)
        return;

    for(int i = 0; i < img->r; i++)
    {
        if(img->map[i] != NULL)
        {
            free(img->map[i]); 
            img->map[i] = NULL;
        }
    }
    free(img);
}

void print_image(Image* img)
{
    if(img == NULL || img->map == NULL)
        return;

    for(int i = 0; i < img->r; i++)
    {   
        for(int j = 0; j < img->c; j++)
        {
            printf("%d ", img->map[i][j]);
        }
        printf("\n");
    }
}

Image* load_image(char* path_to_file)
{
    FILE* f = fopen(path_to_file, "r");
    if(f == NULL)
        return NULL;
    
    int r, c;
    fscanf(f, "%d %d", &r, &c);

    Image* img = create_image(r, c);
    
    for(int i = 0; i < r; i++)
    {
        for(int j = 0; j < c; j++)
        {
            fscanf(f, "%d", img->map[i] + j);
        }
    }
    return img;
}

void switch_lines(Line* l1, Line* l2)
{
    int x_start, x_end, y_start, y_end, len;

    x_start = l1->x_start;
    y_start = l1->y_start;
    x_end = l1->x_end;
    y_end = l1->y_end;
    len = l1->len;

    l1->x_start = l2->x_start;
    l1->y_start = l2->y_start;
    l1->x_end = l2->x_end;
    l1->y_end = l2->y_end;

    l2->x_start = x_start;
    l2->y_start = y_start;
    l2->x_end = x_end;
    l2->y_end = y_end;

}

void longest_HLine(Image* img)
{
    Line longest_line = {0};
    Line l = {0};

    bool is_line_set = false;
    
    for(int i = 0; i < img->r; i++)
    {
        for(int j = 0; j < img->c; i++)
        {
            if(img->map[i][j] == 0)
            {
                (0)
            }
        }
    }
}
