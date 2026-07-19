#ifndef BOOTLOADER_H
#define BOOTLOADER_H

int verify_firmware(const char *firmware,
                    const char *signature,
                    const char *public_key);

#endif
