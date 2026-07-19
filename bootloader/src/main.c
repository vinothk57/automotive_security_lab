#include <stdio.h>
#include "bootloader.h"

int main(void)
{
    printf("=== Secure Boot Bootloader ===\n");

    if (verify_firmware("../../firmware/firmware.bin",
                        "../../firmware/firmware.sig",
                        "../../keys/public.pem"))
    {
        printf("Firmware verified.\n");
        printf("Booting application...\n");
    }
    else
    {
        printf("Firmware verification FAILED.\n");
    }

    return 0;
}
