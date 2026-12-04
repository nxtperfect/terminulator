#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_LINES 50
#define MAX_CHARS_PER_LINE 256
#define X_LINES_OFFSET 20
#define Y_LINES_OFFSET 12

struct WindowProperties {
    int originX;
    int originY;
    int width;
    int height;
    int borderSize;
    int screenNumber;
};

struct DisplayWindowContext {
    Display *display;
    Window window;
    GC gc;
};

struct WindowProperties createDefaultWindowProperties();
Display *getDisplay();
Window createWindow(Display *display);

int displayLoop(void);

const char *parseSpecialKeysyms(const char *keysym);
char *getKeysymToString(XKeyEvent *xkey);
char *getOutputFromCommandFile(char *command, char *buffer);
FILE *returnOutputOfRanCommand(char *command);
char *returnCommandOutput(FILE *output, char *outputBuffer);
void printCommandOutput(struct DisplayWindowContext displayWindowContext,
                        /* struct WindowProperties windowProperties, */
                        char *command);
char *runCommand(char *command);
void splitIntoArrayOfLines(char *outputBuffer,
                           char lines[][MAX_CHARS_PER_LINE]);
char *removeLastCharacter(char *text);
void drawString(struct DisplayWindowContext displayWindowContext, char *buffer);
void drawLinesOfText(struct DisplayWindowContext displayWindowContext,
                     char lines[][MAX_CHARS_PER_LINE]);
bool isEscape(XKeyEvent *event);
bool isSafeIncrementLines(int linesIndex);
bool isSafeIncrementChars(int charInLineIndex);
