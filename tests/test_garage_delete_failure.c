#include <assert.h>
#include <stdio.h>
#include <string.h>
#define PATH_CAP 256
static char g_userdir[] = "user";
static char g_folders[1][32] = {"track"};
static char g_garage_files[1][32] = {"car.svm"};
static int g_folder_pick = 0, g_folder_n = 1, g_file_pick = 0, g_garage_file_n = 1;
static int fail_remove, removes, loads, forgets, scans, saves, opens, existing;
static int str_eq(const char *a, const char *b) { return strcmp(a,b) == 0; }
static int fake_remove(const char *path) {
    assert(strcmp(path, "user/Settings/track/car.svm") == 0);
    removes++;
    return fail_remove ? -1 : 0;
}
#define remove fake_remove
static void gal_file(const char *folder, const char *name, char *out, size_t cap) {
    snprintf(out, cap, "%s/%s", folder, name);
}
static void gal_load(void) { loads++; }
static void gal_forget(const char *file) { assert(strcmp(file,"track/car.svm") == 0); forgets++; }
static void files_scan(void) { scans++; }
static const char *save_name(void) { return "name"; }
static int save_path(const char *name, char *out, size_t cap) { (void)name; snprintf(out,cap,"save"); return 1; }
static int file_exists(const char *path) { (void)path; return existing; }
static void nav_open(const char *page) { assert(strcmp(page,"GARAGE_SAVE_FILE_OVERWRITE_CONFIRMATION") == 0); opens++; }
static int save_to(const char *name) { assert(strcmp(name,"name") == 0); saves++; return 1; }
#include "garage_delete_bodies.inc"
int main(void) {
    fail_remove = 1;
    assert(garage_button("APP_BUTTON_GARAGE_DELETESETUP") == -1);
    assert(removes == 1 && loads == 0 && forgets == 0 && scans == 0 && g_file_pick == 0);
    g_file_pick = -1;
    assert(garage_button("APP_BUTTON_GARAGE_DELETESETUP") == -1);
    assert(removes == 1 && loads == 0 && forgets == 0 && scans == 0 && g_file_pick == -1);
    g_file_pick = 0; fail_remove = 0;
    assert(garage_button("APP_BUTTON_GARAGE_DELETESETUP") == 0);
    assert(removes == 2 && loads == 1 && forgets == 1 && scans == 1 && g_file_pick == -1);
    assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP") == 0 && saves == 1);
    existing = 1;
    assert(garage_button("APP_BUTTON_GARAGE_SAVESETUP") == -1 && opens == 1 && saves == 1);
    assert(garage_button("APP_BUTTON_GARAGE_SAVESETUPCONFIRMATION") == 0 && saves == 2);
    assert(garage_button("unrelated") == 0);
    puts("garage delete failure and success: ok");
    return 0;
}
