/*HELP vote H_CMD
  &T/vote [question]
  Start a global server vote that lasts 15 seconds.
  Players vote with &T/yes&S or &T/no&S
  */

/*HELP yes H_CMD
  &T/yes
  Vote yes on the current vote
  */

/*HELP no H_CMD
  &T/no
  Vote no on the current vote
  */

#include <string.h>
#include <time.h>
#include "cmdvote.h"

#if INTERFACE
#define UCMD_VOTE \
{N"vote", &cmd_vote}, \
{N"yes", &cmd_vote_yes}, \
{N"no", &cmd_vote_no}
#endif

#define VOTE_DURATION 15
#define MAX_VOTERS 256

typedef struct {
	char question[512];
	time_t end_time;
	int yes_count;
	int no_count;
	char voters[MAX_VOTERS][32];
	int voter_count;
	int active;
} vote_state_t;

static vote_state_t current_vote = {0};

	static int
voter_already_voted(char * voter_id)
{
	for (int i = 0; i < current_vote.voter_count; i++) {
		if (strcmp(current_vote.voters[i], voter_id) == 0)
			return 1;
	}
	return 0;
}

	static void
register_voter(char * voter_id)
{
	if (current_vote.voter_count < MAX_VOTERS) {
		strcpy(current_vote.voters[current_vote.voter_count], voter_id);
		current_vote.voter_count++;
	}
}

	static void
end_vote()
{
	if (!current_vote.active)
		return;

	current_vote.active = 0;

	printf_chat("&TVote ended&S");
	printf_chat("&TThe question was:&S %s", current_vote.question);
	printf_chat("&TAyes: %d | Noes: %d | Total: %d", 
			current_vote.yes_count, 
			current_vote.no_count,
			current_vote.voter_count);

	if (current_vote.yes_count > current_vote.no_count)
		printf_chat("&GVote PASSED&S");
	else if (current_vote.no_count > current_vote.yes_count)
		printf_chat("&RVote FAILED&S");
	else if (current_vote.voter_count > 0)
		printf_chat("&YVote is a TIE&S");
}

	void
cmd_vote(char * UNUSED(cmd), char * arg)
{
	if (!arg || *arg == 0) {
		printf_chat("&WUsage: /vote [question]");
		return;
	}

	if (current_vote.active && current_vote.end_time > time(0)) {
		printf_chat("&WA vote is already in progress. Wait for it to finish.");
		return;
	}

	// Start new vote
	memset(&current_vote, 0, sizeof(vote_state_t));
	strncpy(current_vote.question, arg, sizeof(current_vote.question) - 1);
	current_vote.question[sizeof(current_vote.question) - 1] = 0;
	current_vote.end_time = time(0) + VOTE_DURATION;
	current_vote.active = 1;
	current_vote.yes_count = 0;
	current_vote.no_count = 0;
	current_vote.voter_count = 0;

	printf_chat("&TA new global vote has started&S");
	printf_chat("&TThe question is:&S %s", current_vote.question);
	printf_chat("&TTime remaining: %d seconds", VOTE_DURATION);
	printf_chat("&TVote with &T/yes&S or &T/no&S");
}

	void
cmd_vote_yes(char * UNUSED(cmd), char * UNUSED(arg))
{
	time_t now = time(0);

	if (!current_vote.active || current_vote.end_time <= now) {
		if (!current_vote.active || current_vote.voter_count > 0)
			end_vote();
		printf_chat("&WNothing to agree with or decline");
		return;
	}

	// Check if player already voted
	if (voter_already_voted(user_id)) {
		printf_chat("&WYou have already voted");
		return;
	}

	// Register vote
	register_voter(user_id);
	current_vote.yes_count++;

	int remaining = current_vote.end_time - now;
	printf_chat("@&2%s&S voted &GYES&S (%d left, %d remaining)", 
			user_id, current_vote.voter_count, remaining);

	// Check if everyone voted or time expired
	if (current_vote.end_time <= now) {
		end_vote();
	}
}

	void
cmd_vote_no(char * UNUSED(cmd), char * UNUSED(arg))
{
	time_t now = time(0);

	// Check if vote is active
	if (!current_vote.active || current_vote.end_time <= now) {
		if (!current_vote.active || current_vote.voter_count > 0)
			end_vote();
		printf_chat("&WNo active vote in progress");
		return;
	}

	// Check if player already voted
	if (voter_already_voted(user_id)) {
		printf_chat("&WYou have already voted");
		return;
	}

	// Register vote
	register_voter(user_id);
	current_vote.no_count++;

	int remaining = current_vote.end_time - now;
	printf_chat("@&1%s&S voted &RNO&S (%d left, %d remaining)", 
			user_id, current_vote.voter_count, remaining);

	// Check if time expired
	if (current_vote.end_time <= now) {
		end_vote();
	}
}
