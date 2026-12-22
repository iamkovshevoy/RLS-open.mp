// audit compat: player lookup by id or (part of) nick, backed by sscanf's "u" specifier.
// Replaces ReturnUser/IsNumeric from the old RLS.inc (hand-written, English messages, unused params).
// New code should use `extract params -> new player:targetid` instead.

#if defined _RLS_PLAYER_LOOKUP_INC
	#endinput
#endif
#define _RLS_PLAYER_LOOKUP_INC

// Returns the connected player matching the first token of `text` (id or nick part),
// or INVALID_PLAYER_ID if nobody or more than one player matches.
stock Player_FromText(const text[])
{
	new targetid = INVALID_PLAYER_ID;

	if (sscanf(text, "u", targetid))
	{
		return INVALID_PLAYER_ID;
	}

	return targetid;
}
