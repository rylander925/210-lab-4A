/*
COMSC-210 | Lab 4A | Rylan Der
IDE Used: Visual Studio Code
*/

#include <vector>
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

struct Color {
    Color(int r, int g, int b): r(r), g(g), b(b) {}
    int r;
    int g;
    int b;
};

/**
 * Returns a random color hue.
 * @return Integer between 0 and 255 inclusive.
 */
int RandomHue();

/**
 * Prints a table of color hues.
 * @param colors Vector of colors to display R G B values of
 * @param width Width of column text excluding delimeter
 * @param columnDelimeter Delimeter between columns and on both sides of the table
 * @param lineChar Character of the line seperating the table lables from the values
 */
void OutputColors(const vector<Color>& colors, int width = 9, string columnDelimeter = " | ", char lineChar = '=');

/**
 * Prints a centered string.
 * @param text Printed string
 * @param width Width of the string.
 */
void OutputCentered(string text, int width);

/**
 * Prints a table row. Divides text in given vector as different columns.
 * @param text Vector of strings. Each element is displayed as a seperate column.
 * @param width Width of row elements, excluding delimeter width
 * @param columnDelimeter Delimeter between row elements and on both sides of the row.
 */
void OutputRow(vector<string> text, int width, string columnDelimeter = " | ");

/**
 * Changes console text to a given color.
 * @param color Color of console text.
 * @note Uses ANSI escape codes. Color will persist until changed or reset with another ANSI escape code.
 * @warning May not correctly display on some terminals, printing garbage when called.
 */
void SetTextColor(Color color);

/**
 * Resets any text formating from ANSI escape codes
 */
void ResetTextColor();

int main() {
    //seed random number generator
    srand(time(0)); 
    const int NUM_COLOR_RANGE = 25;
    const int MIN_COLORS = 25;
    const int NUM_COLORS = (rand() % (NUM_COLOR_RANGE + 1)) + MIN_COLORS;

    //fill vector with random colors
    vector<Color> colors;
    for(unsigned int i = 0; i < NUM_COLORS; i++) {
        Color newColor(RandomHue(), RandomHue(), RandomHue());
        colors.push_back(newColor);
    }

    OutputColors(colors);
}

void OutputColors(const vector<Color>& colors, int width, string columnDelimeter, char lineChar) {
    //uses a stringstream to create a line of characters
    string line = (stringstream("") << setfill(lineChar) << setw(width) << "").str();

    //print table header
    OutputRow({"Color #", "R Value", "G Value", "B Value"}, width, columnDelimeter);
    OutputRow(vector<string>(4, line), width, columnDelimeter);

    //print table body, coloring each row with their respective color
    for(unsigned int i = 0; i < colors.size(); i++) {
        SetTextColor(colors.at(i));
        OutputRow({to_string(i + 1) + ".", to_string(colors.at(i).r), to_string(colors.at(i).g), to_string(colors.at(i).b) }, width, columnDelimeter);
    }

    ResetTextColor();
}

void OutputRow(vector<string> text, int width, string columnDelimeter) {
    cout << columnDelimeter;
    //centers each text element and seperates them w/ delimeter
    for (string col : text) {
        OutputCentered(col, width);
        cout << columnDelimeter;
    }
    cout << endl;
}

void OutputCentered(string text, int width) {
    //centers text by moving half of excess space behind text
    //integer division so odd spaced text is further to the right
    int backSpacing = (width - text.size()) / 2; 
    cout << right << setw(width - backSpacing) << text << setw(backSpacing) << "" << left;
}

int RandomHue() {
    static const int HUE_RANGE = 255;
    return (rand() % (HUE_RANGE + 1));
}

void SetTextColor(Color color) {
    //Prints to console ANSI code to set text to a given RGB Value
    cout << "\033[38;2;" << color.r << ";" << color.g << ";" << color.b << "m";
}

void ResetTextColor() {
    //Prints to console ANSI code to reset text formatting
    cout << "\033[0m";
}
