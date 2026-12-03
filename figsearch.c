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
    int row_start;
    int column_start;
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
int test(char* file_path);
void longest_HLine(Image* img, Line *line);
void longest_VLine(Image* img, Line *line);
void biggest_rectangle(Image* img, Line* line);


int main(int argc, char** argv)
{

    //---------------- user input ----------------
    if(argc == 1)
    {
        fprintf(stderr, "No arguments.\n");
        return 1;
    }

    if(strcmp(argv[1], "--help") == 0) 
    {
        show_help();
        return 0;
    }

    if(argc < 3)
    {
        fprintf(stderr, "Invalid number of arguments.\n");
        return 1;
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

    //---------------- test filepath and image ----------------
    int test_success = test(argv[2]);

    if(test_success)
    {
        fprintf(stderr, "Invalid\n");
        return 1;
    }

    Image *img = load_image(argv[2]);

    if(img == NULL)
    {
        fprintf(stderr, "Image could not be loaded.\n");
        return 1;
    }

    Line line = {0};

    //---------------- user input handling ----------------
    switch(selectedOption)
    {
        case HLINE:
            longest_HLine(img, &line);
            break;

        case VLINE:
            longest_VLine(img, &line);
            break;

        case ERROR:
            free_image(img);
            fprintf(stderr, "Invalid option.\n");
            return 1;

        case SQUARE:
            biggest_rectangle(img, &line);
            break;
            
        case TEST:
            fprintf(stdout, "Valid\n");
            free_image(img);
            return 0;

        default:
            break;
    }

    if(line.len == 0) // means function didn't find line/square, so length is 0
    {
        printf("Not found\n");
        return 0;
    }
    
    //---------------- function's output ----------------
    switch(selectedOption)
    {
        case HLINE:
            printf("%d %d %d %d\n", line.row_start, line.column_start, line.row_start, line.column_start + line.len - 1);
            break;

        case VLINE:
            printf("%d %d %d %d\n", line.row_start, line.column_start, line.row_start + line.len - 1, line.column_start);
            break;

        case SQUARE:
            printf("%d %d %d %d\n", line.row_start, line.column_start, line.row_start + line.len - 1, line.column_start + line.len - 1);

        default:
            break;
    }
    
    free_image(img);

    img = NULL;

    return test_success;
}


void show_help()
{
    fprintf(stdout, "figsearch [arg] [file_path]\n" 
        "args:\n\t- hline (Finds the longest horizontal line, row is preferred)\n\t" 
        "- vline (Finds the longest vertical line, row is preferred)\n\t" 
        "- square (Finds the biggest square, won't take filling into an account, row is preferred)\n");
}

Image* create_image(int r, int c)
{
    if(!r || !c)
        return NULL;
    
    Image* img = malloc(sizeof(Image));

    if(img == NULL)
        return NULL;

    img->r = 0;
    img->c = c;
    
    img->map = calloc(r, sizeof(int*));

    if(img->map == NULL)
    {
        free(img);
        return NULL;
    }

    for(int i = 0; i < r; i++)
    {
        img->map[i] = calloc(c, sizeof(int));

        if(img->map[i] == NULL) //if columns aren't allocated, free columns that were allocated succesfully, then return NULL
        {
            for(int j = 0; j < img->r; j++)
            {
                free(img->map[j]);
                img->map[j] = NULL;
            }
            free(img->map);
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
    {
        free(img);
        return;
    }

    for(int i = 0; i < img->r; i++)
    {
        if(img->map[i] != NULL)
        {
            free(img->map[i]); 
            img->map[i] = NULL;
        }
    }
    free(img->map);
    img->map = NULL;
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

    if(!r || !c)
    {
        fclose(f);
        return NULL;
    }
    Image* img = create_image(r, c);

    if(img == NULL)
    {
        fclose(f);
        return NULL;
    }

    for(int i = 0; i < r; i++)
    {
        for(int j = 0; j < c; j++)
        {
            fscanf(f, "%d", img->map[i] + j);
        }
    }
    fclose(f);
    return img;
}


int test(char* file_path)
{
    FILE *f = fopen(file_path, "r");
    if(f == 0)
        return 1;
    int r, c, r_c;

    int scan_success = fscanf(f, "%d %d", &r, &c);

    if(scan_success != 2 || r < 0 || c < 0)
    {
        fclose(f);
        return 1;
    }
    
    r_c = r * c;

    int a;
    for(int i = 0; i < r_c; i++)
    {
        scan_success = fscanf(f, "%d", &a);

        if(scan_success <= 0 || a < 0 || a > 1)
        {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void longest_HLine(Image* img, Line* line)
{
    Line longest_l = {0};
    Line l = {0};

    for(int i = 0; i < img->r; i++)
    {
        for(int j = 0; j < img->c; j++)
        {
            if(img->map[i][j] >= 1)
            {
                if(l.len == 0)
                {
                    l.row_start = i;
                    l.column_start = j;
                }

                l.len +=1;
            }

            else
            {
                if(l.len > longest_l.len)
                {
                    longest_l.row_start = l.row_start;
                    longest_l.column_start = l.column_start;
                    longest_l.len = l.len;
                }
                l.len = 0;
            }
        }

        if(l.len > longest_l.len) // if the end of the column is reached, see which of the lines is bigger, since the else condition won't trigger
        {
            longest_l.row_start = l.row_start;
            longest_l.column_start = l.column_start;
            longest_l.len = l.len;
        }
        l.len = 0;
    }

    line->row_start = longest_l.row_start;
    line->column_start = longest_l.column_start;
    line->len = longest_l.len;
}

void longest_VLine(Image* img, Line* line)
{
    Line longest_l = {0};
    Line l = {0};
    for(int i = 0; i < img->r; i++)
    {
        for(int j = 0; j < img->c; j++)
        {
            if(img->map[i][j] == 1)
            {
                l.row_start = i;
                l.column_start = j;
                l.len = 1;
                int current_r = i + 1;

                while(current_r < img->r) // first find 1 in row, then check the column
                {
                    if(img->map[current_r][j] == 1)
                    {
                        l.len++;
                        current_r++;
                    }
                    else
                        break;
                }
                if(l.len > longest_l.len)
                {
                    longest_l.row_start = l.row_start;
                    longest_l.column_start = l.column_start;
                    longest_l.len = l.len;
                }
                l.len = 0;
            }
        }
    }

    line->row_start = longest_l.row_start;
    line->column_start = longest_l.column_start;
    line->len = longest_l.len;
}

void biggest_rectangle(Image* img, Line* line)
{
    if(img == NULL || line == NULL)
        return;

    int c = img->c;
    int r = img->r;
    Image *right = create_image(r, c);
    Image *down = create_image(r, c);

    //right table

    for(int i = r - 1; i >=0; i--)
    {
        right->map[i][c-1] = img->map[i][c-1]; // iterate right to left, starting from the next-to-last column (the last column is left unchanged)

        for(int j = c - 2; j >=0; j--)
        {
            if(img->map[i][j] == 1)
            {
                right->map[i][j] = right->map[i][j+1] + 1;
            }
            else
                right->map[i][j] = 0;
        }
    }

    //down table
    for(int i = c - 1; i >= 0; i--)
    {
        down->map[r - 1][i] = img->map[r-1][i]; // iterate down to up, starting from the next-to-last row (the last row is left unchanged)

        for(int j = r - 2; j >= 0; j--)
        {
            if(img->map[j][i] == 1)
            {
                down->map[j][i] = down->map[j + 1][i] + 1;
            }
            else
            {
                down->map[j][i] = 0;
            }
        }
    }

    // find square algorhitm
    int max_s;
    line->len = 0;

    for(int i = 0; i < r; i++)
    {

        for(int j = 0; j < c; j++)
        {

            if (img->map[i][j] != 1)
                continue;

            max_s = right->map[i][j];
            
            if (down->map[i][j] < max_s) // we need to check the lowest value between right map coord value and down map coord value, because rectangle has all 4 sides equal
                max_s = down->map[i][j];
            
            for (int k = max_s; k > line->len; k--) // we then proceed to find the rectangle; if we can't find the rectangle, we lower the size of the edge and if it's still bigger than our biggest rectangle edge, we try to find that rectangle
            {
                if (right->map[i + k - 1][j] >= k && // lower right map coord >= k (including k because k is still bigger)
                    down->map[i][j + k - 1] >= k) // rightmost down map coord >= k (including k because k is still bigger)
                {
                    line->len = k;
                    line->row_start = i;
                    line->column_start = j;
                    break;
                }
            }
        }
    }

    free_image(right);
    free_image(down);
}