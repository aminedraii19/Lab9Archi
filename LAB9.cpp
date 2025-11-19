#include <iostream.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

void show_status_bytes() {
    clrscr();
    cout << "=== Keyboard Status Bytes ===" << endl;
    cout << "Press Shift, Ctrl, Alt keys to see status bytes" << endl;
    cout << "ESC to exit" << endl << endl;

    // BIOS data area addresses for keyboard status
    unsigned char far* status_byte1 = (unsigned char far*)0x0417;
    unsigned char far* status_byte2 = (unsigned char far*)0x0418;

    cout << "Status Byte 1 (0040:0017):" << endl;
    cout << "Bit 0: Right Shift, Bit 1: Left Shift" << endl;
    cout << "Bit 2: Ctrl, Bit 3: Alt" << endl;
    cout << "Bit 4: ScrollLock, Bit 5: NumLock, Bit 6: CapsLock" << endl;
    cout << "Bit 7: Insert" << endl << endl;

    cout << "Status Byte 2 (0040:0018):" << endl;
    cout << "Bit 0: Left Ctrl, Bit 1: Left Alt" << endl;
    cout << "Bit 2: Right Ctrl, Bit 3: Right Alt" << endl;
    cout << "Bit 4: ScrollLock pressed, Bit 5: NumLock pressed" << endl;
    cout << "Bit 6: CapsLock pressed, Bit 7: SysReq pressed" << endl << endl;

    cout << "Press modifier keys (Shift, Ctrl, Alt) to see status..." << endl;

    unsigned char scan = 0, ascii = 0;
    unsigned char prev_status1 = 0, prev_status2 = 0;

    while (1) {
        // Read current status bytes
        unsigned char status1 = *status_byte1;
        unsigned char status2 = *status_byte2;

        // Check if status changed (any modifier key pressed/released)
        if (status1 != prev_status1 || status2 != prev_status2) {
            prev_status1 = status1;
            prev_status2 = status2;

            clrscr();
            cout << "=== Keyboard Status Bytes ===" << endl;
            cout << "Press modifier keys (Shift, Ctrl, Alt) to see status" << endl;
            cout << "ESC to exit" << endl << endl;

            // Show scan code and ASCII for the last detected key
            if (scan != 0 || ascii != 0) {
                printf("Last detected: Scan=0x%02X, ASCII=0x%02X", scan, ascii);
                if (ascii >= 32 && ascii < 127) printf(" '%c'", ascii);
                printf("\n\n");
            }
            else {
                cout << "Press modifier keys..." << endl << endl;
            }

            // Show Status Byte 1 in detail
            cout << "Status Byte 1 (0040:0017) = 0x" << hex << (int)status1 << dec << endl;
            cout << "Right Shift:  " << ((status1 & 0x01) ? "ON " : "OFF") << endl;
            cout << "Left Shift:   " << ((status1 & 0x02) ? "ON " : "OFF") << endl;
            cout << "Ctrl:         " << ((status1 & 0x04) ? "ON " : "OFF") << endl;
            cout << "Alt:          " << ((status1 & 0x08) ? "ON " : "OFF") << endl;
            cout << "ScrollLock:   " << ((status1 & 0x10) ? "ON " : "OFF") << endl;
            cout << "NumLock:      " << ((status1 & 0x20) ? "ON " : "OFF") << endl;
            cout << "CapsLock:     " << ((status1 & 0x40) ? "ON " : "OFF") << endl;
            cout << "Insert:       " << ((status1 & 0x80) ? "ON " : "OFF") << endl;

            cout << endl;

            // Show Status Byte 2 in detail
            cout << "Status Byte 2 (0040:0018) = 0x" << hex << (int)status2 << dec << endl;
            cout << "Left Ctrl:    " << ((status2 & 0x01) ? "ON " : "OFF") << endl;
            cout << "Left Alt:     " << ((status2 & 0x02) ? "ON " : "OFF") << endl;
            cout << "Right Ctrl:   " << ((status2 & 0x04) ? "ON " : "OFF") << endl;
            cout << "Right Alt:    " << ((status2 & 0x08) ? "ON " : "OFF") << endl;
            cout << "ScrollLock P: " << ((status2 & 0x10) ? "ON " : "OFF") << endl;
            cout << "NumLock P:    " << ((status2 & 0x20) ? "ON " : "OFF") << endl;
            cout << "CapsLock P:   " << ((status2 & 0x40) ? "ON " : "OFF") << endl;
            cout << "SysReq:       " << ((status2 & 0x80) ? "ON " : "OFF") << endl;

            cout << "\n\nPress ESC to exit..." << endl;
        }

        // Check for key press (non-blocking)
        if (kbhit()) {
            asm{
                mov ah, 0x00
                int 0x16
                mov ascii, al
                mov scan, ah
            }

            if (ascii == 27) break; // ESC pressed
        }

        delay(100); // Small delay to prevent excessive CPU usage
    }
}

void show_shift_alt_ctrl_demo() {
    clrscr();
    cout << "=== Shift/Alt/Ctrl Status Demo ===" << endl;
    cout << "Hold Shift, Alt, or Ctrl keys to see status" << endl;
    cout << "ESC to exit" << endl << endl;

    unsigned char far* status_byte1 = (unsigned char far*)0x0417;
    unsigned char far* status_byte2 = (unsigned char far*)0x0418;

    unsigned char scan = 0, ascii = 0;
    unsigned char prev_status1 = 0, prev_status2 = 0;

    while (1) {
        // Read current status bytes
        unsigned char status1 = *status_byte1;
        unsigned char status2 = *status_byte2;

        // Check if status changed
        if (status1 != prev_status1 || status2 != prev_status2) {
            prev_status1 = status1;
            prev_status2 = status2;

            clrscr();
            cout << "=== Shift/Alt/Ctrl Status ===" << endl;
            cout << "Hold Shift, Alt, or Ctrl keys to see status" << endl;
            cout << "ESC to exit" << endl << endl;

            if (scan != 0 || ascii != 0) {
                printf("Last detected: Scan=0x%02X, ASCII=0x%02X", scan, ascii);
                if (ascii >= 32 && ascii < 127) printf(" '%c'", ascii);
                printf("\n\n");
            }

            // Show modifier keys status
            cout << "MODIFIER KEYS STATUS:" << endl;
            cout << "====================" << endl;
            cout << "Right Shift:  " << ((status1 & 0x01) ? "PRESSED" : "released") << endl;
            cout << "Left Shift:   " << ((status1 & 0x02) ? "PRESSED" : "released") << endl;
            cout << "Ctrl:         " << ((status1 & 0x04) ? "PRESSED" : "released") << endl;
            cout << "Alt:          " << ((status1 & 0x08) ? "PRESSED" : "released") << endl;

            cout << endl << "EXTENDED MODIFIERS:" << endl;
            cout << "====================" << endl;
            cout << "Left Ctrl:    " << ((status2 & 0x01) ? "PRESSED" : "released") << endl;
            cout << "Left Alt:     " << ((status2 & 0x02) ? "PRESSED" : "released") << endl;
            cout << "Right Ctrl:   " << ((status2 & 0x04) ? "PRESSED" : "released") << endl;
            cout << "Right Alt:    " << ((status2 & 0x08) ? "PRESSED" : "released") << endl;

            cout << "\n\nPress ESC to exit..." << endl;
        }

        // Check for key press (non-blocking)
        if (kbhit()) {
            asm{
                mov ah, 0x00
                int 0x16
                mov ascii, al
                mov scan, ah
            }

            if (ascii == 27) break;
        }

        delay(100);
    }
}

void show_binary_status() {
    clrscr();
    cout << "=== Binary Status Bytes ===" << endl;
    cout << "Press Shift, Ctrl, Alt keys to see binary status" << endl;
    cout << "ESC to exit" << endl << endl;

    unsigned char far* status_byte1 = (unsigned char far*)0x0417;
    unsigned char far* status_byte2 = (unsigned char far*)0x0418;

    unsigned char scan = 0, ascii = 0;
    unsigned char prev_status1 = 0, prev_status2 = 0;

    while (1) {
        // Read current status bytes
        unsigned char status1 = *status_byte1;
        unsigned char status2 = *status_byte2;

        // Check if status changed
        if (status1 != prev_status1 || status2 != prev_status2) {
            prev_status1 = status1;
            prev_status2 = status2;

            clrscr();
            cout << "=== Binary Status Bytes ===" << endl;
            cout << "Press Shift, Ctrl, Alt keys to see binary status" << endl;
            cout << "ESC to exit" << endl << endl;

            if (scan != 0 || ascii != 0) {
                printf("Last detected: Scan=0x%02X, ASCII=0x%02X", scan, ascii);
                if (ascii >= 32 && ascii < 127) printf(" '%c'", ascii);
                printf("\n\n");
            }

            // Show binary representation
            int i;
            cout << "Status Byte 1 (0040:0017): ";
            for (i = 7; i >= 0; i--) {
                cout << ((status1 >> i) & 1);
            }
            cout << " = 0x" << hex << (int)status1 << dec << endl;

            cout << "Status Byte 2 (0040:0018): ";
            for (i = 7; i >= 0; i--) {
                cout << ((status2 >> i) & 1);
            }
            cout << " = 0x" << hex << (int)status2 << dec << endl;

            cout << "\nBit positions:" << endl;
            cout << "Byte1: 7-Insert 6-CapsLock 5-NumLock 4-ScrollLock 3-Alt 2-Ctrl 1-LShift 0-RShift" << endl;
            cout << "Byte2: 7-SysReq 6-CapsP 5-NumP 4-ScrollP 3-RAlt 2-RCtrl 1-LAlt 0-LCtrl" << endl;

            cout << "\nPress ESC to exit..." << endl;
        }

        // Check for key press (non-blocking)
        if (kbhit()) {
            asm{
                mov ah, 0x00
                int 0x16
                mov ascii, al
                mov scan, ah
            }

            if (ascii == 27) break;
        }

        delay(100);
    }
}

void main() {
    int choice;

    do {
        clrscr();
        cout << "=== Lab 9: Keyboard Status Bytes ===" << endl;
        cout << "1. Show detailed status bytes" << endl;
        cout << "2. Shift/Alt/Ctrl demo" << endl;
        cout << "3. Show binary status" << endl;
        cout << "4. Exit" << endl;
        cout << "Choice: ";

        choice = getch();
        cout << choice << endl;

        switch (choice) {
        case '1': show_status_bytes(); break;
        case '2': show_shift_alt_ctrl_demo(); break;
        case '3': show_binary_status(); break;
        case '4': cout << "Exiting..." << endl; break;
        default: cout << "Invalid choice!" << endl; getch();
        }
    } while (choice != '4');
}
