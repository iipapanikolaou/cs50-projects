#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pair_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);
int pairMargin(int pairIndex);
bool hasCycles(int current,int target,bool visited[]);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    // for (int i = 0;i<pair_count;i++)
    // {
    //     printf("%i\n",pairMargin(i));
    // }
    sort_pairs();
    //     for (int i = 0;i<pair_count;i++)
    // {
    //     printf("%i\n",pairMargin(i));
    // }
    lock_pairs();
    print_winner();
    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    // Check if given input matches with any of the candidates name
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i], name) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    // Starting from the first preference add one head-to-head victory for every other next
    // opponnment
    for (int rank = 0; rank < candidate_count - 1; rank++)
    {
        for (int subrank = rank + 1; subrank < candidate_count; subrank++)
        {
            preferences[ranks[rank]][ranks[subrank]]++;
        }
    }
    return;
}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    // Starting from the first preference add one head-to-head victory for every other next
    // opponnment
    for (int i = 0; i < candidate_count - 1; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            if (preferences[i][j] > preferences[j][i])
            {
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count++;
                continue;
            }
            if (preferences[i][j] < preferences[j][i])
            {
                pairs[pair_count].winner = j;
                pairs[pair_count].loser = i;
                pair_count++;
            }
        }
    }
    return;
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{
    int winnerVotes = 0;
    int loserVotes = 0;
    pair dummyPair;
    dummyPair.winner = -1;
    dummyPair.loser = -1;

    for (int i = 0; i < pair_count; i++)
    {
        for (int j = 0; j < pair_count - (i + 1); j++)
        {
            if (pairMargin(j) < pairMargin(j + 1))
            {
                dummyPair.winner = pairs[j].winner;
                dummyPair.loser = pairs[j].loser;

                pairs[j].winner = pairs[j + 1].winner;
                pairs[j].loser = pairs[j + 1].loser;

                pairs[j + 1].winner = dummyPair.winner;
                pairs[j + 1].loser = dummyPair.loser;
            }
        }
    }
    return;
}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    bool visited[candidate_count];
    bool result;
    for (int i = 0; i < pair_count; i++)
    {
        for (int j=0;j<candidate_count;j++)
        {
            visited[j]=false;
        }
        result = hasCycles(pairs[i].loser,pairs[i].winner,visited);
        if (!result)
        {
            locked[pairs[i].winner][pairs[i].loser] = true;
        }
    }
    return;
}

bool hasCycles(int current,int target,bool visited[])
{
    if (current == target)
    {
        return true;
    }

    visited[current]=true;

    for (int i = 0; i < candidate_count; i++)
    {
        if (!visited[i] && locked[current][i])
        {
            if (hasCycles(i,target,visited))
            {
                return true;
            }
        }
    }

    return false;

}

// Print the winner of the election
void print_winner(void)
{
    int noLockCounter=0;
    int winner = -1;
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            if (!locked[j][i])
            {
                noLockCounter++;
            }
        }

        if (noLockCounter == candidate_count)
        {
            printf("%s\n", candidates[i]);
            return;
        }

        noLockCounter=0;

    }

    return;
}

// Get the number of voters who prefer the preferred candidate
int pairMargin(int pairIndex)
{
    int winnerIndex = pairs[pairIndex].winner;
    int loserIndex = pairs[pairIndex].loser;
    int winnerVotes = preferences[winnerIndex][loserIndex];
    int loserVotes = preferences[loserIndex][winnerIndex];
    return winnerVotes - loserVotes;
}
