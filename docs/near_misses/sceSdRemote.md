# sceSdRemote

**Assembly comparison only. Do not run this draft.** Command 0x8140
returns an uninitialized value and the loop reads more arguments than
some callers supply. Both issues must be resolved before integration.

The [draft](sceSdRemote.c) reproduces all 132 words. With only that
object substituted for the original assembly in an isolated link, the
ROM compared equal to retail. The normal build still uses assembly.
The SDK `va_arg` macro reads the low word of an eight-byte integer slot.
The loop counts up from zero to six in C. The period compiler changes
that to a countdown from five and schedules the RPC client address
before the initial count. Writing the countdown directly in C exchanges
those two instructions. Direct conversion from a 64-bit integer adds two
shifts. The extra quadword in the stack frame remains unexplained.

## Callers and the unresolved result

There are 25 direct calls across five functions. The movie audio reset and
start routines use 0x8010 and 0x80E0, and the SPU reset uses 0x8010.
`sceSdRemoteCallbackInit` sends 0xE620 with no payload. The one call in
`MovieAudio_SendToIop` uses 0x8100 and masks the low 24 bits of the return
value for the playback position. The return type cannot be changed to
`void`. There is no direct call with 0x8140 and no pointer to this
function in the data section.

The 0x8140 path returns the incoming value of $17 at 0x1E2A98. The only
load into $17 other than restoring it at exit occurs at 0x1E2AC4, after
the other two paths call the RPC client. Returning the RPC result on
0x8140 changes the function length to 130 words. The absence of this
command from the game callers does not define a fallback result.

Initialising the result to zero or to the input mode gives 134 words.
Neither value represents the incoming saved register.

## Callback registrations

The SDK header provides the client, end function and callback types.
`_sdrCB` invokes three no-argument functions and three channel handlers.
The receive packet distinguishes the latter by channel and parameter.
The draft decodes one integer registration word at a time at the EE
boundary. Reusing a single union across the whole function gave 129
instructions. Decoding in small inlined helpers restored all 132.
This is an EE representation check. The union is unsuitable for
transferring native callback addresses on a 64-bit host.

## Forwarded words

There are 25 direct jumps to this function with a link in the executable.
All 25 corresponding C calls use mode one. The counts below exclude
the mode and command.

| Command | Calls | Supplied words | Additional words copied |
| --- | ---: | ---: | ---: |
| 0x8010 | 20 | 2 | 4 |
| 0x80E0 | 3 | 4 | 2 |
| 0x8100 | 1 | 2 | 4 |
| 0xE620 | 1 | 0 | 6 |

The EE saves seven integer argument registers after the mode. The first
supplies the command. The loop at 0x1E2938 copies all six remaining low
words to words 1 through 6 in the shared buffer. Word 0 holds the address
of that buffer on entry to the RPC call. Words 7 through 15 are untouched
by the wrapper. A host port should collect only the fields the caller
supplies for its command. The register save area is not a portable source
of additional arguments.

## Argument count check

In `sceSdRemoteCallbackInit`, the six registers following the command
still contain 0x00350000 when the call at 0x1E2B3C executes. The
instructions starting at 0x1E2AF4 loaded that value to address the
callback table. The caller supplies no payload. Passing six explicit
zeros in a scratch build grew that caller from 53 to 59 instructions.

A comparison that counted the arguments by command and returned
the RPC result on 0x8140 emitted 177 words against 132. Moving the
dispatch into a fixed-argument inline helper kept the same length.
These tests used the SDK variadic declaration. They establish no
return convention for a host implementation of 0x8140.

## Retail instruction test

A small integer interpreter stepped the retail wrapper, including its
delay slots. A substitute for `sceSifCallRpc` recorded the nine call
arguments and wrote a chosen reply for a normal receive. The 540 cases
covered ten commands, three input modes, both channel selections, three
incoming values for the saved register and three replies. The test
checked the outgoing words, callback assignments, buffer lengths and
return value. It did not execute the comparison draft or emulate the IOP.

For the ordinary commands the client sends 64 bytes and receives 16
into the same buffer. The wrapper returns its first word. Command 0x8130
sends 64 bytes from the caller's buffer with no receive and reads the
shared buffer's first word. Command 0x8140 receives 64 bytes into the
caller's buffer. Its result changed with the incoming saved register
independently of the simulated RPC return.
