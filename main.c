#include <stdio.h>
#include <stdint.h>

typedef enum {
    IMAGE_FILE_MACHINE_UNKNOWN    = 0x0,
    IMAGE_FILE_MACHINE_ALPHA      = 0x184,
    IMAGE_FILE_MACHINE_ALPHA64    = 0x284,
    IMAGE_FILE_MACHINE_AM33       = 0x1d3,
    IMAGE_FILE_MACHINE_AMD64      = 0x8664,
    IMAGE_FILE_MACHINE_ARM        = 0x1c0,
    IMAGE_FILE_MACHINE_ARM64      = 0xaa64,
    IMAGE_FILE_MACHINE_ARM64EC    = 0xA641,
    IMAGE_FILE_MACHINE_ARM64X     = 0xA64E,
    IMAGE_FILE_MACHINE_ARMNT      = 0x1c4,
    IMAGE_FILE_MACHINE_AXP64      = 0x284,
    IMAGE_FILE_MACHINE_EBC        = 0xebc,
    IMAGE_FILE_MACHINE_I386       = 0x14c,
    IMAGE_FILE_MACHINE_IA64       = 0x200,
    IMAGE_FILE_MACHINE_LOONGARCH32= 0x6232,
    IMAGE_FILE_MACHINE_LOONGARCH64= 0x6264,
    IMAGE_FILE_MACHINE_M32R       = 0x9041,
    IMAGE_FILE_MACHINE_MIPS16     = 0x266,
    IMAGE_FILE_MACHINE_MIPSFPU    = 0x366,
    IMAGE_FILE_MACHINE_MIPSFPU16  = 0x466,
    IMAGE_FILE_MACHINE_POWERPC    = 0x1f0,
    IMAGE_FILE_MACHINE_POWERPCFP  = 0x1f1,
    IMAGE_FILE_MACHINE_R3000BE    = 0x160,
    IMAGE_FILE_MACHINE_R3000      = 0x162,
    IMAGE_FILE_MACHINE_R4000      = 0x166,
    IMAGE_FILE_MACHINE_R10000     = 0x168,
    IMAGE_FILE_MACHINE_RISCV32    = 0x5032,
    IMAGE_FILE_MACHINE_RISCV64    = 0x5064,
    IMAGE_FILE_MACHINE_RISCV128   = 0x5128,
    IMAGE_FILE_MACHINE_SH3        = 0x1a2,
    IMAGE_FILE_MACHINE_SH3DSP     = 0x1a3,
    IMAGE_FILE_MACHINE_SH4        = 0x1a6,
    IMAGE_FILE_MACHINE_SH5        = 0x1a8,
    IMAGE_FILE_MACHINE_THUMB      = 0x1c2,
    IMAGE_FILE_MACHINE_WCEMIPSV2  = 0x169
} MachineType;

typedef struct {
    uint16_t value;
    const char *name;
    const char *desc;
} MachineInfo;

static const MachineInfo machine_table[] = {
    {0x0,    "IMAGE_FILE_MACHINE_UNKNOWN",    "The content of this field is assumed to be applicable to any machine type"},
    {0x184,  "IMAGE_FILE_MACHINE_ALPHA",      "Alpha AXP, 32-bit address space"},
    {0x284,  "IMAGE_FILE_MACHINE_ALPHA64",    "Alpha 64, 64-bit address space"},
    {0x1d3,  "IMAGE_FILE_MACHINE_AM33",       "Matsushita AM33"},
    {0x8664, "IMAGE_FILE_MACHINE_AMD64",      "x64"},
    {0x1c0,  "IMAGE_FILE_MACHINE_ARM",        "ARM little endian"},
    {0xaa64, "IMAGE_FILE_MACHINE_ARM64",      "ARM64 little endian"},
    {0xA641, "IMAGE_FILE_MACHINE_ARM64EC",    "ABI that enables interoperability between native ARM64 and emulated x64 code."},
    {0xA64E, "IMAGE_FILE_MACHINE_ARM64X",     "Binary format that allows both native ARM64 and ARM64EC code to coexist in the same file."},
    {0x1c4,  "IMAGE_FILE_MACHINE_ARMNT",      "ARM Thumb-2 little endian"},
    {0x284,  "IMAGE_FILE_MACHINE_AXP64",      "AXP 64 (Same as Alpha 64)"},
    {0xebc,  "IMAGE_FILE_MACHINE_EBC",        "EFI byte code"},
    {0x14c,  "IMAGE_FILE_MACHINE_I386",       "Intel 386 or later processors and compatible processors"},
    {0x200,  "IMAGE_FILE_MACHINE_IA64",       "Intel Itanium processor family"},
    {0x6232, "IMAGE_FILE_MACHINE_LOONGARCH32", "LoongArch 32-bit processor family"},
    {0x6264, "IMAGE_FILE_MACHINE_LOONGARCH64", "LoongArch 64-bit processor family"},
    {0x9041, "IMAGE_FILE_MACHINE_M32R",       "Mitsubishi M32R little endian"},
    {0x266,  "IMAGE_FILE_MACHINE_MIPS16",     "MIPS16"},
    {0x366,  "IMAGE_FILE_MACHINE_MIPSFPU",    "MIPS with FPU"},
    {0x466,  "IMAGE_FILE_MACHINE_MIPSFPU16",  "MIPS16 with FPU"},
    {0x1f0,  "IMAGE_FILE_MACHINE_POWERPC",    "Power PC little endian"},
    {0x1f1,  "IMAGE_FILE_MACHINE_POWERPCFP",  "Power PC with floating point support"},
    {0x160,  "IMAGE_FILE_MACHINE_R3000BE",    "MIPS I compatible 32-bit big endian"},
    {0x162,  "IMAGE_FILE_MACHINE_R3000",      "MIPS I compatible 32-bit little endian"},
    {0x166,  "IMAGE_FILE_MACHINE_R4000",      "MIPS III compatible 64-bit little endian"},
    {0x168,  "IMAGE_FILE_MACHINE_R10000",     "MIPS IV compatible 64-bit little endian"},
    {0x5032, "IMAGE_FILE_MACHINE_RISCV32",    "RISC-V 32-bit address space"},
    {0x5064, "IMAGE_FILE_MACHINE_RISCV64",    "RISC-V 64-bit address space"},
    {0x5128, "IMAGE_FILE_MACHINE_RISCV128",   "RISC-V 128-bit address space"},
    {0x1a2,  "IMAGE_FILE_MACHINE_SH3",        "Hitachi SH3"},
    {0x1a3,  "IMAGE_FILE_MACHINE_SH3DSP",     "Hitachi SH3 DSP"},
    {0x1a6,  "IMAGE_FILE_MACHINE_SH4",        "Hitachi SH4"},
    {0x1a8,  "IMAGE_FILE_MACHINE_SH5",        "Hitachi SH5"},
    {0x1c2,  "IMAGE_FILE_MACHINE_THUMB",      "Thumb"},
    {0x169,  "IMAGE_FILE_MACHINE_WCEMIPSV2",  "MIPS little-endian WCE v2"},
};

static const MachineInfo* find_machine_info(uint16_t machine) {
    size_t n = sizeof(machine_table)/sizeof(machine_table[0]);
    for (size_t i = 0; i < n; ++i) {
        if (machine_table[i].value == machine) {
            return &machine_table[i];
        }
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <exe_file>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        perror("fopen");
        return 1;
    }
    uint32_t offset = 0;
    fseek(f, 0x3c, SEEK_SET);
    fread(&offset, sizeof(offset), 1, f);
    fseek(f, offset + 4, SEEK_SET);
    uint16_t machine = 0;
    fread(&machine, sizeof(machine), 1, f);
    fclose(f);

    printf("Machine: 0x%.4x\n", machine);
    const MachineInfo *info = find_machine_info(machine);
    if (info) {
        printf("%s\n%s\n", info->name, info->desc);
    } else {
        printf("Unknown machine type.\n");
    }
    return 0;
}
