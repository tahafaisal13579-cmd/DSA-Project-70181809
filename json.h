// =============================================================
//  json.h  -  HELPER FILE (not part of the data structures)
//
//  The browser understands text in "JSON" format, for example:
//      {"msg":"10 < 50 -> go left","hl":{"50":"visit"}}
//  These helpers build that text and record the animation steps.
//  The data structure files only call:
//      color(value, "visit")   -> paint a node a colour
//      label(index, "temp")    -> write a label above a list node
//      addStep("message")      -> save one step of the animation
// =============================================================
#pragma once
#include <string>
using namespace std;

// ---------- small text helpers ----------
string str(int x) {                       // number -> text
    return to_string(x);
}

string quote(string s) {                  // put "quotes" around text
    string out = "\"";
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '"' || s[i] == '\\') out += '\\';
        out += s[i];
    }
    return out + "\"";
}

void addItem(string& list, string item) { // add to a comma separated list
    if (list != "") list += ",";
    list += item;
}

// ---------- colours (which node is highlighted) ----------
int    colorKey[200];
string colorName[200];
int    colorCount = 0;

void color(int key, string name) {
    for (int i = 0; i < colorCount; i++) {
        if (colorKey[i] == key) { colorName[i] = name; return; }
    }
    colorKey[colorCount] = key;
    colorName[colorCount] = name;
    colorCount++;
}
void clearColors() { colorCount = 0; }

// ---------- labels (text above linked list nodes) ----------
int    labelKey[200];
string labelName[200];
int    labelCount = 0;

void label(int key, string name) {
    labelKey[labelCount] = key;
    labelName[labelCount] = name;
    labelCount++;
}
void clearLabels() { labelCount = 0; }

// ---------- the list of animation steps ----------
string steps  = "";   // all steps of the current operation
string output = "";   // text for the "Output" box on the page

void startSteps() {   // call at the start of every operation
    steps = "";
    output = "";
    clearColors();
    clearLabels();
}

// Save one step. 'extra' can add more data (like the whole tree).
void addStep(string message, string type = "", string extra = "") {
    string colors = "";
    for (int i = 0; i < colorCount; i++)
        addItem(colors, quote(str(colorKey[i])) + ":" + quote(colorName[i]));

    string labels = "";
    for (int i = 0; i < labelCount; i++)
        addItem(labels, quote(str(labelKey[i])) + ":" + quote(labelName[i]));

    string step = "{\"msg\":" + quote(message) + ",\"cls\":" + quote(type) +
                  ",\"hl\":{" + colors + "},\"tags\":{" + labels + "}";
    if (output != "") step += ",\"out\":" + quote(output);
    step += extra + "}";
    addItem(steps, step);
}

string errorReply(string message) {
    return "{\"ok\":false,\"error\":" + quote(message) + "}";
}
