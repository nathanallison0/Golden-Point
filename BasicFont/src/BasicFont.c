#include <string.h>
#include <stdlib.h>
#include <SDL3Start.h>
#include "../include/BasicFont.h"

#define BF_NUM_CHARS 49

const char BF_CHARS[BF_NUM_CHARS][BF_CHAR_HEIGHT][BF_CHAR_WIDTH] = {
    { // A
        {0,1,1,1,0},
        {1,0,0,0,1},
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1}
    },
    { // B
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,1,1,1,0}
    },
    { // C
        {0,1,1,1,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {0,1,1,1,0}
    },
    { // D
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,0}
    },
    { // E
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,1,1,1,0},
        {1,0,0,0,0},
        {1,1,1,1,1}
    }, // F
    {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,1,1,1,0},
        {1,0,0,0,0},
        {1,0,0,0,0}
    },
    { // G
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,1,1,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    },
    { // H
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1}
    },
    { // I
        {0,1,1,1,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,1,1,1,0}
    },
    { // J
        {1,1,1,1,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {1,0,1,0,0},
        {1,1,1,0,0}
    },
    { // K
        {1,0,0,1,0},
        {1,0,1,0,0},
        {1,1,0,0,0},
        {1,0,1,0,0},
        {1,0,0,1,0}
    },
    { // L
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,0}
    },
    { // M
        {1,0,0,0,1},
        {1,1,0,1,1},
        {1,0,1,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1}
    },
    { // N
        {1,0,0,0,1},
        {1,1,0,0,1},
        {1,0,1,0,1},
        {1,0,0,1,1},
        {1,0,0,0,1}
    },
    { // O
        {0,1,1,1,0},
        {1,0,0,0,1},
        {1,0,1,0,1},
        {1,0,0,0,1},
        {0,1,1,1,0}
    },
    { // P
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,1,1,1,0},
        {1,0,0,0,0},
        {1,0,0,0,0}
    },
    { // Q
        {0,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,1,1},
        {0,1,1,1,1}
    },
    { // R
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,1,1,1,0},
        {1,0,0,1,0},
        {1,0,0,0,1}
    },
    { // S
        {0,1,1,1,1},
        {1,0,0,0,0},
        {0,1,1,1,0},
        {0,0,0,0,1},
        {1,1,1,1,0}
    },
    { // T
        {1,1,1,1,1},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0}
    },
    { // U
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {0,1,1,1,0}
    },
    { // V
        {1,0,0,0,1},
        {1,0,0,0,1},
        {0,1,0,1,0},
        {0,1,0,1,0},
        {0,0,1,0,0}
    },
    { // W
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,1,0,1},
        {1,1,0,1,1}
    },
    { // X
        {1,0,0,0,1},
        {0,1,0,1,0},
        {0,0,1,0,0},
        {0,1,0,1,0},
        {1,0,0,0,1}
    },
    { // Y
        {1,0,0,0,1},
        {0,1,0,1,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0}
    },
    { // Z
        {1,1,1,1,1},
        {0,0,0,1,0},
        {0,0,1,0,0},
        {0,1,0,0,0},
        {1,1,1,1,1}
    },
    { // 0
        {0,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {0,1,1,1,0}
    },
    { // 1
        {0,0,1,0,0},
        {0,1,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,1,1,1,0}
    },
    { // 2
        {0,1,1,0,0},
        {1,0,0,1,0},
        {0,0,1,0,0},
        {0,1,0,0,0},
        {1,1,1,1,0}
    },
    { // 3
        {1,1,1,0,0},
        {0,0,0,1,0},
        {1,1,1,0,0},
        {0,0,0,1,0},
        {1,1,1,0,0}
    },
    { // 4
        {1,0,0,1,0},
        {1,0,0,1,0},
        {1,1,1,1,0},
        {0,0,0,1,0},
        {0,0,0,1,0}
    },
    { // 5
        {0,1,1,1,0},
        {1,0,0,0,0},
        {1,1,1,1,0},
        {0,0,0,1,0},
        {1,1,1,1,0}
    },
    { // 6
        {1,1,1,1,0},
        {1,0,0,0,0},
        {1,1,1,1,0},
        {1,0,0,1,0},
        {1,1,1,1,0}
    },
    { // 7
        {1,1,1,1,0},
        {0,0,0,1,0},
        {0,0,1,0,0},
        {0,1,0,0,0},
        {1,0,0,0,0}
    },
    { // 8
        {0,1,1,0,0},
        {1,0,0,1,0},
        {0,1,1,0,0},
        {1,0,0,1,0},
        {0,1,1,0,0}
    },
    { // 9
        {1,1,1,1,0},
        {1,0,0,1,0},
        {1,1,1,1,0},
        {0,0,0,1,0},
        {1,1,1,1,0}
    },
    { // period (.)
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,1,1,0,0},
        {0,1,1,0,0}
    },
    { // question mark (?)
        {0,1,1,0,0},
        {1,0,0,1,0},
        {0,0,1,0,0},
        {0,0,0,0,0},
        {0,0,1,0,0}
    },
    { // exclamation mark (!)
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,0,0,0},
        {0,0,1,0,0}
    },
    { // greater than (>)
        {1,1,0,0,0},
        {0,0,1,1,0},
        {0,0,0,0,1},
        {0,0,1,1,0},
        {1,1,0,0,0}
    },
    { // underscore (_)
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {1,1,1,1,1}
    },
    { // colon (:)
        {1,1,0,0,0},
        {1,1,0,0,0},
        {0,0,0,0,0},
        {1,1,0,0,0},
        {1,1,0,0,0}
    },
    { // apostrophe (')
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0}
    },
    { // open square bracket ([) 
        {0,1,1,1,0},
        {0,1,0,0,0},
        {0,1,0,0,0},
        {0,1,0,0,0},
        {0,1,1,1,0}
    },
    { // close square bracket (])
        {0,1,1,1,0},
        {0,0,0,1,0},
        {0,0,0,1,0},
        {0,0,0,1,0},
        {0,1,1,1,0}
    },
    { // open parenthesis (() 
        {0,0,1,1,1},
        {0,1,0,0,0},
        {0,1,0,0,0},
        {0,1,0,0,0},
        {0,0,1,1,1}
    },
    { // close parenthesis ())
        {1,1,1,0,0},
        {0,0,0,1,0},
        {0,0,0,1,0},
        {0,0,0,1,0},
        {1,1,1,0,0}
    },
    { // dash (-)
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,1,1,1,0},
        {0,0,0,0,0},
        {0,0,0,0,0}
    },
    { // comma (,)
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,1,0,0},
        {0,1,0,0,0}
    }
};

const char *BF_ALLCHARS = "abcdefghijklmnopqrstuvwxyz0123456789.?!>_:'[]()-,";

typedef struct {
    char lower;
    char upper;
} char_key;

#define BF_NUM_CHAR_KEYS 7
const char_key BF_CHAR_KEYS[BF_NUM_CHAR_KEYS] = {
    {'1', '!'},
    {'/', '?'},
    {'.', '>'},
    {'-', '_'},
    {';', ':'},
    {'9', '('},
    {'0', ')'}
};

char BF_GetUpperCharKey(char lower_key) {
    for (int i = 0; i < BF_NUM_CHAR_KEYS; i++) {
        if (BF_CHAR_KEYS[i].lower == lower_key) {
            return BF_CHAR_KEYS[i].upper;
        }
    }

    return -1;
}

int BF_GetCharIndex(char character) {
    // If character is uppercase (char values 65 through 90), change it to lowercase (add 32 to char value)
    if (65 <= character && character <= 90) character += 32;

    // Find index of character in array
    for (int i = 0; i < BF_NUM_CHARS; i++) {
        if (BF_ALLCHARS[i] == character) return i;
    }

    // If the character was not found, return error
    return -1;
}

int BF_char_x = 0;
int BF_char_y = 0;
int BF_char_line_x = 0;
int BF_char_font_size;
rgba BF_char_color;

void BF_SetTextAttrs(int x, int y, int font_size, rgba color) {
    BF_char_line_x = x;
    BF_char_x = x;
    BF_char_y = y;
    BF_char_font_size = font_size;
    BF_char_color = color;
}

void BF_Newline(void) {
    BF_char_x = BF_char_line_x;
    BF_char_y += BF_char_font_size * (BF_CHAR_HEIGHT + 1);
}

void BF_AdvancePos(void) {
    BF_char_x += BF_char_font_size * (BF_CHAR_WIDTH + 1);
}

void BF_DrawChar(char c) {
    // If char is newline, advance to next line
    if (c == '\n') {
        BF_Newline();
        return;
    }

    int char_index = BF_GetCharIndex(c);

    // Draw character if valid
    if (char_index != -1) {
        for (int row = 0; row < BF_CHAR_HEIGHT; row++) {
            for (int col = 0; col < BF_CHAR_WIDTH; col++) {
                if (BF_CHARS[char_index][row][col]) {
                    draw_rect_rgba(
                        BF_char_x + (col * BF_char_font_size),
                        BF_char_y + (row * BF_char_font_size),
                        BF_char_font_size, BF_char_font_size,
                        BF_char_color
                    );
                }
            }
        }
    }

    BF_AdvancePos();
}

void BF_FillText(char *text, Uint8 font_size, int wrap_length, rgba font_color, bool draw_cursor) {
    size_t length = strlen(text);

    // Iterate though each character in the text
    for (size_t i = 0; i < length; i++) {
        char this_char = text[i];

        // If the character is a newline, go to beginning of next line
        if (this_char == '\n') {
            BF_Newline();
            continue;
        }
            
        BF_DrawChar(this_char);

        // If the next character will exceed the wrap length, go to next line
        if (wrap_length != -1 && (BF_char_x - BF_char_line_x) + (font_size * (BF_CHAR_WIDTH)) >= wrap_length) {
            BF_char_x = BF_char_line_x;
            BF_char_y += font_size * (BF_CHAR_HEIGHT + 1);
        }
    }

    // Draw cursor
    if (draw_cursor) {
        draw_rect_rgba(BF_char_x, BF_char_y, font_size * BF_CHAR_WIDTH, font_size * BF_CHAR_HEIGHT, font_color);
    }
}

void BF_DrawText(char *text, int x, int y, int font_size, int wrap_length, rgba font_color, bool show_cursor) {
    BF_SetTextAttrs(x, y, font_size, font_color);
    BF_FillText(text, font_size, wrap_length, font_color, show_cursor);
}

int BF_DrawChars(char *text, int amount) {
    for (int i = 0; i < amount; i++) {
        BF_DrawChar(text[i]);
    }
    return amount;
}

alstring *BF_WriteTextWordWrap(char *text, int font_size, int wrap_length, int *num_lines) {
    alstring *rendered = alstring_init(10);

    int wrap_length_chars = (wrap_length + font_size) / (font_size * (BF_CHAR_WIDTH + 1));
    int line_count = 1;

    // If there isn't room to draw a single char, draw as one column
    if (wrap_length_chars <= 2) {
        size_t text_length = strlen(text);
        for (size_t i = 0; i < text_length; i++) {
            if (text[i] != ' ' && text[i] != '\n') {
                alstring_append(rendered, text[i]);
                alstring_append(rendered, '\n');
                line_count++;
            }
        }
        if (num_lines) {
            *num_lines = line_count;
        }
        return rendered;
    }

    int write_col = 0;
    bool drawing = true;
    while (drawing) {
        char *sep_addr = strchr(text, ' ');
        char *newline_addr = strchr(text, '\n');

        // If there is a newline before the space, separate by newline
        if (newline_addr && newline_addr < sep_addr) {
            sep_addr = newline_addr;
        }

        // If there are no spaces left, draw until end of text
        if (!sep_addr) {
            sep_addr = strchr(text, '\0');
            drawing = false;
        }

        int word_char_count = sep_addr - text;

        // If word is longer than wrap length, wrap by char
        if (word_char_count >= wrap_length_chars) {
            // Draw up until wrap x
            text += alstring_appendsub(rendered, text, wrap_length_chars - write_col);
            alstring_append(rendered, '\n'); line_count++;

            // Draw full rows of text until rest of word will fit in a row
            while (sep_addr - text > wrap_length_chars) {
                text += alstring_appendsub(rendered, text, wrap_length_chars);
                alstring_append(rendered, '\n'); line_count++;
            }

            // Draw remaining chars
            write_col = alstring_appendsub(rendered, text, sep_addr - text);
            text += write_col;
        } else {
            // The word fits within wrap length
            // If drawing will end us past wrap length (word won't fit), newline
            if (write_col + word_char_count > wrap_length_chars) {
                alstring_append(rendered, '\n'); line_count++;
                write_col = 0;
            }

            // Draw word
            int written = alstring_appendsub(rendered, text, sep_addr - text);
            write_col += written;
            text += written;
        }
        
        // Add separator
        if (sep_addr == newline_addr) {
            alstring_append(rendered, '\n'); line_count++;
            write_col = 0;
        } else {
            alstring_append(rendered, ' ');
            write_col++;
        }
        text++;
    }

    if (num_lines) {
        *num_lines = line_count;
    }
    return rendered;
}

alstring *alstring_init(int alloc) {
    alstring* s = (alstring *) malloc(sizeof(*s));
    s->text = malloc(sizeof(char) * alloc);
    s->text[0] = '\0';
    s->len = 1;
    s->alloc = alloc;
    return s;
}

void alstring_append(alstring *str, char c) {
    if (str->len % str->alloc == 0) {
        str->text = realloc(str->text, sizeof(char) * (str->len + str->alloc));
        //printf("allocated %zu\n", str->len + str->alloc);
    }
    str->text[str->len - 1] = c;
    str->len++;
    str->text[str->len - 1] = '\0';
}

size_t alstring_appendsub(alstring *a, char *text, int length) {
    for (int i = 0; i < length; i++) {
        alstring_append(a, text[i]);
    }
    return length;
}

void alstring_pop(alstring *str) {
    if (str->len > 1) {
        if (--str->len % str->alloc == 0) {
            str->text = realloc(str->text, sizeof(char) * str->len);
        }
        str->text[str->len - 1] = '\0';
    }
}

void alstring_clear(alstring *str) {
    str->text = realloc(str->text, sizeof(char) * str->alloc);
    str->text[0] = '\0';
    str->len = 1;
}

void alstring_destroy(alstring *str) {
    free(str->text);
    free(str);
}