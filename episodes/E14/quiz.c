// E14 exercise (not on screen as a run): predict nm letters
static int hits = 3;
int limit;
const int max_len = 64;
extern int verbose;

int check(int x)
{
    hits++;
    return x < max_len + limit && verbose;
}
