# sceSifInitCmd

The [partial C draft](sceSifInitCmd.c) emits 143 words against 158 in the
retail function. Of the 158 positions, 155 differ after masking relocations.
It omits both interrupt-control sequences. It is suitable for comparing
instruction order only. It must never run in place of the SDK routine.

## Evidence

The linked map identifies the command data at 0x01B76758, the command
DMA handler ID at 0x01B76754 and the software registers at 0x01B76880.
The handler table has 32 pairs of function and data pointers. The code
clears both words of each entry, clears 32 software registers in descending
order and installs `_change_addr` and `_set_sreg` in the first two entries.
The draft uses the command records from the adjacent SDK members.

After flushing the cache the function checks the DMA status and channel 5,
registers the handler and enables the channel. A nonzero saved IOP address
selects the change-address command. On first initialisation the routine
waits for the flag in register 4, reads the IOP address from register 2,
publishes it and the command data address, then sends the initialisation
command with a 20-byte packet.

## Missing instructions

At entry the executable disables interrupts, synchronises and reads the
processor status until bit 0x10000 is clear. It enables interrupts after
installing the handlers and before the cache flush. The period compiler's
ordinary C control flow does not generate those operations. Rule 23 excludes
a new non-VU0 assembly block. The draft marks both gaps. The executable
therefore continues to use the original assembly.
