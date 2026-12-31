#define TELEMREAD_PIT_STATE_TEST 1
#include "../tools/telemread.c"
#include <assert.h>

static char *contents(FILE *f) {
    assert(fflush(f) == 0);
    assert(fseek(f, 0, SEEK_END) == 0);
    long n = ftell(f);
    assert(n >= 0);
    assert(fseek(f, 0, SEEK_SET) == 0);
    char *out = (char *)calloc((size_t)n + 1, 1);
    assert(out != NULL);
    assert(fread(out, 1, (size_t)n, f) == (size_t)n);
    return out;
}

static int csv_fields(const char *s) {
    int fields = 1, quoted = 0;
    for (const char *p = s; *p && *p != '\n'; p++) {
        if (*p == '"') quoted = !quoted;
        else if (*p == ',' && !quoted) fields++;
    }
    return fields;
}

static const char *old_header =
    "et,session,lap,lapDist,track,x,y,z,speed,gear,rpm,thr,brk,steer,clutch,"
    "ax,ay,az,fuel,phase,w_fl,w_fr,w_rl,w_rr,"
    "grip_fl,grip_fr,grip_rl,grip_rr,surf_fl,surf_fr,surf_rl,surf_rr,"
    "sus_fl,sus_fr,sus_rl,sus_rr,wear_fl,wear_fr,wear_rl,wear_rr,"
    "tfl_c,tfr_c,trl_c,trr_c,bt_fl,bt_fr,bt_rl,bt_rr,nveh,ambient,tracktemp,"
    "yaw_deg,slip_deg,latf_fl,latf_fr,latf_rl,latf_rr,load_fl,load_fr,load_rl,load_rr\n";

static void check_header(int with_pit) {
    FILE *f = tmpfile(); assert(f != NULL);
    write_csv_header(f, with_pit);
    char *s = contents(f);
    if (with_pit) {
        size_t n = strlen(old_header);
        assert(strncmp(s, old_header, n - 1) == 0);
        assert(strcmp(s + n - 1, ",inPits\n") == 0);
        assert(csv_fields(s) == 62);
    } else {
        assert(strcmp(s, old_header) == 0);
        assert(csv_fields(s) == 61);
    }
    free(s); fclose(f);
}

static void check_row(int with_pit, int expected_state) {
    rfShared s; memset(&s, 0, sizeof(s));
    s.numVehicles = 1;
    s.vehicle[0].isPlayer = 1;
    s.vehicle[0].control = 0;
    s.vehicle[0].inPits = (unsigned char)expected_state;
    FILE *f = tmpfile(); assert(f != NULL);
    assert(write_csv_row(f, &s, with_pit) == 0);
    char *line = contents(f);
    assert(csv_fields(line) == (with_pit ? 62 : 61));
    if (with_pit) {
        char *last = strrchr(line, ',');
        assert(last != NULL && strcmp(last + 1, expected_state ? "1\n" : "0\n") == 0);
    }
    free(line); fclose(f);
}

static void check_reject(rfShared *s, int expected, int expected_matches) {
    int state = 9, player = 99, matches = 99;
    assert(unique_player_pit_state(s, &state, &player, &matches) == expected);
    assert(matches == expected_matches);
    FILE *f = tmpfile(); assert(f != NULL);
    assert(write_csv_row(f, s, 1) == expected);
    assert(ftell(f) == 0); /* a failed selection must not append a false row */
    fclose(f);
}

int main(void) {
    assert(strstr(pit_state_error(0), "no player slot") != NULL);
    assert(strstr(pit_state_error(2), "multiple player slots") != NULL);
    assert(strstr(pit_state_error(-1), "numVehicles") != NULL);
    assert(strstr(pit_state_error(-2), "inPits") != NULL);
    char *args[] = {"telemread", "--pit-state", "out.csv", "--seconds", "1", "--vehicles", NULL};
    int argc = 6, show_vehicles = 0, show_pit_state = 0;
    parse_output_flags(&argc, args, &show_vehicles, &show_pit_state);
    assert(argc == 4 && !strcmp(args[1], "out.csv") && !strcmp(args[2], "--seconds") && !strcmp(args[3], "1"));
    assert(show_vehicles == 1 && show_pit_state == 1);
    rfShared s; memset(&s, 0, sizeof(s));
    s.numVehicles = 1;
    s.vehicle[0].isPlayer = 1; s.vehicle[0].control = 0; s.vehicle[0].inPits = 0;
    int state = -1, player = -1, matches = -1;
    assert(unique_player_pit_state(&s, &state, &player, &matches) == 1 && state == 0 && player == 0 && matches == 1);
    check_row(1, 0);
    s.vehicle[0].inPits = 1;
    assert(unique_player_pit_state(&s, &state, &player, &matches) == 1 && state == 1 && player == 0 && matches == 1);
    check_row(1, 1);
    check_header(0); check_header(1); check_row(0, 0);
    s.numVehicles = 2; s.vehicle[0].isPlayer = 0; s.vehicle[0].control = 0;
    s.vehicle[1].isPlayer = 1; s.vehicle[1].control = 0; s.vehicle[1].inPits = 1;
    assert(unique_player_pit_state(&s, &state, &player, &matches) == 1 && state == 1 && player == 1 && matches == 1);
    check_row(1, 1);
    s.numVehicles = 1;
    s.vehicle[0].isPlayer = 2; check_reject(&s, 0, 0);
    s.vehicle[0].isPlayer = 0; check_reject(&s, 0, 0);
    s.vehicle[0].isPlayer = 1; s.vehicle[0].control = 1; check_reject(&s, 0, 0);
    s.vehicle[0].control = 0; s.numVehicles = 2;
    s.vehicle[1].isPlayer = 1; s.vehicle[1].control = 0; check_reject(&s, 2, 2);
    s.numVehicles = RF_SHARED_MEMORY_MAX_VSI + 1; check_reject(&s, -1, -1);
    s.numVehicles = 1; s.vehicle[0].inPits = 2; check_reject(&s, -2, 1);
    puts("PASS pit-state selection, 0->1, default 61-column compatibility, opt-in 62-column output, no/ambiguous/invalid rejection");
    return 0;
}
