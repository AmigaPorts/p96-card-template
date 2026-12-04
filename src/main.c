/* SPDX-License-Identifier: MPL-2.0 */
#include <dos/dos.h>
#include <exec/memory.h>
#include <exec/resident.h>
#include <boardinfo.h>

#define __NOLIBBASE__
#include <proto/exec.h>

LONG __attribute__((used, section(".text.entry"))) doNotExecute(void)
{
    return -1;
}

extern const char rom_end;
static const char cardName[] = LIBRARY_NAME;
static const char boardName[] = "Example";
static const char versionString[] = VERSION_STRING;
static const ULONG initTable[];

const struct Resident cardResident __attribute__((used, aligned(2))) = {
    RTC_MATCHWORD,
    (struct Resident*)&cardResident,
    (APTR)&rom_end,
    RTF_AUTOINIT,
    LIBRARY_VERSION,
    NT_LIBRARY,
    0,
    (APTR)cardName,
    (APTR)versionString,
    (APTR)initTable
};

static APTR initLib(struct CardBase* card asm("d0"), BPTR segList asm("a0"), struct ExecBase* SysBase asm("a6"))
{
    card->LibBase.lib_Revision = LIBRARY_REVISION;
    card->ExecBase = SysBase;
    card->SegList = (APTR)segList;
    card->Name = (APTR)boardName;
    return card;
}

static APTR openLib(ULONG version asm("d0"), struct CardBase* card asm("a6"))
{
    (void)version;

    ++card->LibBase.lib_OpenCnt;
    card->LibBase.lib_Flags &= ~LIBF_DELEXP;
    return card;
}

static BPTR expungeLib(struct CardBase* card asm("a6"))
{
    card->LibBase.lib_Flags |= LIBF_DELEXP;

    if (card->LibBase.lib_OpenCnt) {
        return 0;
    }

    struct ExecBase* SysBase = card->ExecBase;
    BPTR segList = (BPTR)card->SegList;
    ULONG negative = card->LibBase.lib_NegSize;

    Remove(&card->LibBase.lib_Node);
    FreeMem((UBYTE*)card - negative, negative + card->LibBase.lib_PosSize);
    return segList;
}

static BPTR closeLib(struct CardBase* card asm("a6"))
{
    if (card->LibBase.lib_OpenCnt) {
        --card->LibBase.lib_OpenCnt;
    }

    return card->LibBase.lib_Flags & LIBF_DELEXP ? expungeLib(card) : 0;
}

static ULONG reserved(void)
{
    return 0;
}

static BOOL findCard(struct BoardInfo* board asm("a0"), char** toolTypes asm("a1"),
    struct CardBase* card asm("a6"))
{
    (void)board;
    (void)toolTypes;
    (void)card;

    // Claim a supported board through pcie.library and fill in its memory aperture.
    return FALSE;
}

static BOOL initCard(struct BoardInfo* board asm("a0"), char** toolTypes asm("a1"),
    struct CardBase* card asm("a6"))
{
    (void)board;
    (void)toolTypes;
    (void)card;

    // Install the board's Picasso96 callbacks before publishing the 3D provider.
    return FALSE;
}

static const APTR vectors[] = {
    openLib, closeLib, expungeLib, reserved,
    findCard, initCard, (APTR)-1
};

static const ULONG initTable[] = {sizeof(struct CardBase), (ULONG)vectors, 0, (ULONG)initLib};
