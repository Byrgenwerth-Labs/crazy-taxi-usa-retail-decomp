// names.h -- names of ours for numbers that the source uses in more than one file. The debug info has names for the values of its enums (types.h) only

#ifndef HH_NAMES_H
#define HH_NAMES_H

// Commands to the sound driver on the I/O processor, for Snd_SendRPCMessage. Each is named after the function that sends it. The lowest byte has the
// number of the source, stream, group or core that it is for
#define SND_CMD_SET_MASTER_VOLUME 0x200
#define SND_CMD_SET_EFFECT_VOLUME 0x400
#define SND_CMD_SET_EFFECT_TYPE 0x500
#define SND_CMD_SET_MODE 0x900
#define SND_CMD_SET_GROUP_VOLUME 0xA00
#define SND_CMD_SHOW_INFO 0xB00
#define SND_CMD_GET_MESSAGES 0xC00
#define SND_CMD_GET_KEY_END 0xD00
#define SND_CMD_GET_KEY_ON 0xE00
#define SND_CMD_GET_KEY_OFF 0xF00
#define SND_CMD_STREAM_OPEN 0x10100
#define SND_CMD_STREAM_PLAY 0x10300
#define SND_CMD_STREAM_STOP 0x10400
#define SND_CMD_STREAM_SET_CHANNELS 0x10500
#define SND_CMD_STREAM_SET_VOLUME 0x10600
#define SND_CMD_STREAM_SET_PAN 0x10700
#define SND_CMD_STREAM_SET_PITCH 0x10800
#define SND_CMD_STREAM_SET_MUTE 0x10900
#define SND_CMD_STREAM_GET_MODE 0x10A00
#define SND_CMD_STREAM_GET_TIME 0x10B00
#define SND_CMD_STREAM_GET_TIME_REMAINING 0x10C00
#define SND_CMD_SOURCE_PLAY 0x20200
#define SND_CMD_SOURCE_STOP 0x20300
#define SND_CMD_SOURCE_HAS_ENDED 0x20400
#define SND_CMD_SOURCE_SET_VOLUME 0x20500
#define SND_CMD_SOURCE_SET_PAN 0x20600
#define SND_CMD_SOURCE_SET_PITCH 0x20700

// What Snd_UpdateSources has to do with a source: its member `update`, and the flags of Snd_FlagAllSources and Snd_FlagGroupSources. It sends the driver's
// commands for volume, pan and pitch for the bits 2, 4 and 8, and the one that stops a voice for bit 1
#define SND_FLAG_STOP 1
#define SND_FLAG_VOLUME 2
#define SND_FLAG_PAN 4
#define SND_FLAG_PITCH 8

// Of a button or half of a stick's axis, in the low byte of a member of sInput::state: it has gone down or up in this frame
#define INP_DOWN 1
#define INP_UP 2

// What a controller is, in sInput::type
#define PAD_TYPE_DIGITAL 4
#define PAD_TYPE_ANALOG 7                                   // with motors

// Bits of PDS_PERIPHERAL::on, press and release, the buttons of the Dreamcast's controller, and of PDS_PERIPHERALINFO::type. Sega's names, from general
// knowledge of its library; the code proves only the values
#define PDD_DGT_TB (1 << 1)
#define PDD_DGT_TA (1 << 2)
#define PDD_DGT_ST (1 << 3)
#define PDD_DGT_KU (1 << 4)
#define PDD_DGT_KD (1 << 5)
#define PDD_DGT_KL (1 << 6)
#define PDD_DGT_KR (1 << 7)
#define PDD_DGT_TY (1 << 9)
#define PDD_DGT_TX (1 << 10)
#define PDD_DGT_TR (1 << 16)
#define PDD_DGT_TL (1 << 17)
#define PDD_DEVTYPE_CONTROLLER 0x1
#define PDD_DEVTYPE_VIBRATION 0x100

// What the backup functions of the arcade version's library return below zero. The prefix is recorded (Ps2toBUD_MemoryCardStatus)
#define BUD_GENERIC_ERROR (-65536)
#define BUD_NO_CARD (-255)
#define BUD_UNFORMATTED (-253)
#define BUD_CARD_FULL (-252)
#define BUD_NO_FILE (-251)
#define BUD_FORMAT_FAILED (-192)
#define BUD_FILE_FAILED (-191)
#define BUD_CARD_BAD (-127)
#define BUD_BUSY (-1)

// The places in nlMatrixStack. nlMatrixMode takes them, too; nlInitMatrix shows what they are for
#define MATRIX_CURRENT 0
#define MATRIX_MODEL 1
#define MATRIX_VIEW 2
#define MATRIX_PROJECTION 3

// Game_No: only then MiniGame_No says which of the small games it is
#define GAME_CRAZY_BOX 2

// MiniGame_No: the games of Crazy Box in the order of CrazyBoxName_strTbl (menu.c), which has their names. Some places ask for 17, 18 and 20 as well, which
// the menu can't start
#define BOX_JUMP 0
#define BOX_FLAG 1
#define BOX_BALLOONS 2
#define BOX_BOWLING 3
#define BOX_DRIFT 4
#define BOX_TURN 5
#define BOX_BOUND 6
#define BOX_ZIGZAG 7
#define BOX_RUSH 8
#define BOX_JAM 9
#define BOX_POLE 10
#define BOX_ZIGZAG_2 11
#define BOX_THROUGH 12
#define BOX_PARKING 13
#define BOX_PARTY 14
#define BOX_ATTACK 15

// What SetLandmark is told
#define LANDMARK_NEW 0                                      // a passenger has told where to go
#define LANDMARK_RIDE 1                                     // on the way there: a button brings the picture back
#define LANDMARK_ARRIVED 2                                  // the name alone, at the bottom
#define LANDMARK_OFF 3

// What Drv_StartAction starts, and StartAction and PASSENGER::ActType: the places in the tables of the two GetAddr (rin_Driver.c, rin_Passenger.c), after
// whose functions the names are
#define DRV_DEFAULT 0
#define DRV_BACK_DRIVE 1
#define DRV_GETON 2
#define DRV_DIRECTION 3
#define DRV_GETOFF 4
#define DRV_PICK_UP 5
#define DRV_START 6
#define DRV_IRRITATING 7
#define DRV_CHOIN 8
#define DRV_KLAXON 9
#define PSG_STAND_WAIT 0
#define PSG_LOOK_AT_ME 1
#define PSG_GETON 2
#define PSG_SIT 3
#define PSG_GETOFF 4
#define PSG_IRA_JUMP 5
#define PSG_ESCAPE 6

// sDmaTag.id: the kinds of tags in a list for the DMA controller, as they stand in the tag's highest byte. The numbers are those of Sony's EE manual, and so is
// what they do; the renderer builds its lists of them
#define DMA_CNT 0x10                                        // the data lie directly behind the tag, and the next tag behind them
#define DMA_REF 0x30                                        // the data lie elsewhere
#define DMA_CALL 0x50                                       // other tags, which end with a return
#define DMA_RET 0x60                                        // back to where the call was
#define DMA_END 0x70                                        // the end of the list

// sVifCode.cmd: commands to the interface of a vector unit, from the same manual
#define VIF_NOP 0x00
#define VIF_STCYCL 0x01                                     // how the data that follow are spread
#define VIF_OFFSET 0x02                                     // how far the second buffer is from the first
#define VIF_BASE 0x03                                       // where the first buffer is
#define VIF_FLUSH 0x11                                      // waits until the vector unit and its packets are through
#define VIF_FLUSHA 0x13                                     // the same, and for all other packets
#define VIF_MSCAL 0x14                                      // starts the vector unit's program
#define VIF_DIRECT 0x50                                     // what follows goes to the graphics chip
#define VIF_UNPACK_V4_32 0x6C                               // four numbers of 32 bits for each place in the vector unit's memory

// sRdrSprite::pTexture for a sprite that shows the screen itself: the picture that is being drawn, or the one that is shown, which is the frame before.
// Rdr_SpritePut knows them
#define TEXTURE_THIS_FRAME ((sGfxTexture *) 0xF0000000)
#define TEXTURE_LAST_FRAME ((sGfxTexture *) 0xF0000001)

#endif
