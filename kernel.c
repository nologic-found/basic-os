/**
 *  A very small Kernel that prints and reads from user input
 *
 * @author Kaitlyn, Cecilia, Bradley
 */
// Declare functions
void printString(char *);
void printChar(char);
void readString(char *);
void readSector(char *, int);
void writeSector(char *, int);
void handleInterrupt21(int, int, int, int);
void deleteFile(char *);
void readFile(char *, char *, int *);
void writeFile(char *, char *, int);
void executeProgram(char *, int *);
void terminate();
void handleTimerInterrupt(int, int);
void killProcess(int);
void waitPid(int);

void putInMemory(int, int, char);
void launchProgram(int);
void makeTimerInterrupt();
void returnFromTimer(int, int);

// process table
int processActive[8];
int processStackPointer[8];
int processWaitingOn[8];
// keeps track of the currently running process
int currentProcess;
int p;

main()
{
        char shellBuffer[13312]; // max file size
        makeInterrupt21();

//      interrupt(0x21,8,"this is a test message","testmg",3);
//      interrupt(0x21,4,"shell",0,0);


	for(p = 0; p < 8; p++){
		processActive[p] = 0; 
		processStackPointer[p] = 0xff00;
		processWaitingOn[p] = -1; // a 0 here would refer to the shell pid
	}

	currentProcess = -1; 
    interrupt(0x21,4,"shell",0,0);
    makeTimerInterrupt();

	while(1){}
        return 0;
}


/**
 * Prints character array to screen
 *
 * Detail about Int 10/AH=0Eh
 * https://www.ctyme.com/intr/rb-0106.htm
 *
 * @author Bradley Chaurand
 */
void printString(char *chars)
{
	char end_of_string = 0x0;
	int i = 0;


	while (chars[i] != end_of_string)
	{
//		int ah = 0xe;
//		char al = chars[i];
//		int ax = ah * 256 + al;

		// prints one character at the current cursor position
//		interrupt(0x10, ax, 0, 0, 0);
//		i++;

		// Without this if statement, \t will be interprated as 0
		if (chars[i] == '\t'){
			printChar(' ');
			printChar(' ');
			printChar(' ');
			printChar(' ');

		i++;
		continue;
		}
		printChar(chars[i]);
		i++;

	}
}

/**
 * print a single character
 * @author Kaitlyn
 */
void printChar(char c)
{
	interrupt(0x10, 0xE * 256 + c, 0, 0, 0);
}

/**
 * Read keystroke and display it one screen
 *
 * Detail about Int 16/AH=00h
 * https://www.ctyme.com/intr/rb-1754.htm
 * @author Bradley Chaurand
 */
void readString(char *line)
{
	char key_pressed;
	char enter_key = 0xd;
	char backspace = 0x8;
	char line_feed = 0xa;
	char end_of_string = 0x0;
	char empty_space = 0x20;
	int i = 0;

	//printChar(13); // /r



	while (i < 80)
	{
		key_pressed = interrupt(0x16, 0, 0, 0, 0);

		if (key_pressed != enter_key && key_pressed != backspace)
		{
			printChar(key_pressed);
			line[i] = key_pressed;
			i++;
			continue;
		}
		if (key_pressed == backspace)
		{
			// check that we don't overwrite the shell prompt
			if (i > 0) /* without this, line[-1] could corrupt nearby local variables*/
			{
				/* backspace character only move the cursor to the left*/
				i--;
				// example: doinh to doing
				printChar(backspace);	/* doin|h  cursor moves to the left*/	
				printChar(empty_space); /* doin | empty space is added*/
				printChar(backspace); /* doin| move the cursor once more to the left*/
			}
			continue;
		}
		if (key_pressed == enter_key)
		{
			line[i]= end_of_string; // store the null terminator but only prints \r and \n
			printChar(13); // \r
			printChar(10); // \n
		}
		break;
	}
}

/**
 * Reads the sector at int sector and prints it into the buffer
 * @author Kaityln
 */
void readSector(char *buffer, int sector)
{
	int ah = 2;
	int al = 1;
	int ch = 0;
	int cl = sector + 1;
	int dh = 0;
	int dl = 0x80;
	int ax = ah * 256 + al;
	int cx = ch * 256 + cl;
	int dx = dh * 256 + dl;
	interrupt(0x13, ax, buffer, cx, dx);
}
/**
 * Writes to the sector at int sector?
 *
 * @author Kaitlyn
 */
void writeSector(char *buffer, int sector)
{
	int ah = 3;
	int al = 1;
	int ch = 0;
	int cl = sector + 1;
	int dh = 0;
	int dl = 0x80;
	int ax = ah * 256 + al;
	int cx = ch * 256 + cl;
	int dx = dh * 256 + dl;
	interrupt(0x13, ax, buffer, cx, dx);

}

/**
 * @author Cecilia, Kaitlyn
 */
void handleInterrupt21(int ax, int bx, int cx, int dx)
{

	if (ax == 0)
	{
		printString((char *)bx);
		//		printString(bx);
	}
	else if (ax == 1)
	{
		readString((char *)bx);
		//		readString(bx);
	}
	else if (ax == 2)
	{

		readSector((char *)bx, cx);
		//		readSector(bx, cx);
	}
	else if (ax == 3){
		readFile((char *)bx, (char *)cx, (int *)dx);
	}
	else if (ax == 4)
	{
		executeProgram((char *)bx, (int *)cx);
	}
	else if (ax == 5)
	{
		terminate();
	}
	else if (ax == 6)
	{
		writeSector((char *)bx, cx);
	}
	else if (ax == 7)
	{
		deleteFile((char *)bx);
	}
	else if(ax == 8)
	{

		writeFile((char *)bx, (char *)cx, dx);
	}
	else if(ax == 9)
	{
		killProcess(bx);
	}
	else if(ax == 10)
	{
		waitPid(bx);
	}
	else
	{
		printString("error: value of ax must be between 0-6.");
	}

}


/**
 *@Author Cecilia, Kaitlyn
*/
 
void readFile(char *filename, char *buffer, int *sectorRead){
	// Init
	char dir[512];

        int fileentry; // used to track the entry
        int i; // used to check the 6 entires
        int bufferOffset; // used to avoid overwriting our data when we write to the fileBuffer
        int sectorsLoaded; // used to track how many sectors have already been proccessed

	*sectorRead = 0;

	// Peak inside sector 2
	readSector(dir,2);

	for(fileentry = 0; fileentry <512; fileentry += 32) // Each entry is 32 bytes
	{
		// Search the 6 entries for the right name
		for(i=0; i<6;i++)
		{

			if(filename[i] != dir[fileentry+i])
			{
				// Because we are breaking, sectorRead remains zero
				break;

			}
		}

		// a match requires both filenames to end at the same position
		if(i==6)
		{
			// We are in the first 512 bytes
			bufferOffset = 0;

			// There are only 26 sectors
			for(sectorsLoaded = 0; sectorsLoaded<26; sectorsLoaded++)
			{
				// check the sector in the directory, if it is zero then we have run out of sectors
				if(dir[fileentry+6+sectorsLoaded]==0)
				{
					break;
				}

				readSector(buffer + bufferOffset, dir[fileentry+6+sectorsLoaded]);

				// protect the data you just wrote
				bufferOffset += 512;
				(*sectorRead)++;
			}

			return;
		}
	}
}

/**
 * @Author Kaitlyn, Brad
 *  Cecilia (for Project E)
**/
void executeProgram(char *programName, int* pid){
	// interrupt(0x21,3,"messag", fileBuffer, &sectorsRead);

	int i; // loop var
	int j; // loop var
	char name[6]; // "messag" but for unknown program
	char programBuffer[13312]; // programBuffer
	int sectorsRead;
	int segment;
	int dataseg;

	// find the right name to search

	for(i=0;i<6;i++)
	{
		name[i] = programName[i];

		// correct for names which are less than 6 characters
		if(programName[i] == '\0')
		{
			break;
		}
	}

	// read into buffer
	interrupt(0x21,3, name, programBuffer, &sectorsRead);
	
	if(sectorsRead == 0){

		return;
	}

	//set data segment to the kernels data segment, because the process table variables are global 
	// and stored in the kernels memory
	dataseg = setKernelDataSegment();


	//search process table for an available entry	
	for(i=0; i<8; i++){
		if(processActive[i] == 0){
			break; //found available process entry
		}
	}

	restoreDataSegment(dataseg);
	


	//check if all process slots are being used
	if(i == 8){
		return;
	}

	//calculate the segment where the new program will be loaded
	segment = (i + 2) * 0x1000;


	// copy the program from the buffer into new segment
	//each byte is copied into the new process's memory
	for(j=0; j<13312;j++)
	{
		// putInMemory(targetSegment, startAddress+i, message[i])
		// targetSegment = where in memory
		// startAddress = offset
		putInMemory(segment, 0x0000+j, programBuffer[j]);
	}
	//launchProgram(0x2000);


	//prepares the program for execution
	initializeProgram(segment);

	dataseg = setKernelDataSegment();

	//initialize this process's saved stack pointer
	processStackPointer[i] = 0xff00;

	//mark this process table entry as active
	//1 means process is now loaded and ready to be scheduled
	processActive[i] = 1;

	//rstore the original data segment
	restoreDataSegment(dataseg);

	// get back the pid of parent
	*pid = i; 
}


/**
 * @Author Kaitlyn, Brad
**/
void terminate()
{
//	char shell[6];
//	shell[0] = 's';
//	shell[1] = 'h';
//	shell[2] = 'e';
//	shell[3] = 'l';
//	shell[4] = 'l';
//	shell[5]= '\0';
//	executeProgram(shell);
	int dataseg, i;

	dataseg = setKernelDataSegment();

	for (i = 0; i < 8; i++) { 
		if (processActive[i] == 2 && processWaitingOn[i] == currentProcess){
			processWaitingOn[i]=-1; // process is no longer waiting
			processActive[i] = 1;
		}
	}

	processActive[currentProcess] = 0; // set current process to inactive
	restoreDataSegment(dataseg);

	while(1){}
}


//@Author Cecilia
void deleteFile(char *filename){
	char dir[512]; 
	char map[512];
	int directoryEntry; 	// loop counter 1
	int charIndex;		// loop counter 2, represents the position of the character being compared
	int sector;
	int fileFound;
	int sectorOffset;

	readSector(map, 1); //load map (located at sector 1) into char array
	readSector(dir, 2); //load directory (located at sector 2) into char arrat
	//search through the directory to find the filename, directories are 32 bytes per entry
	for (directoryEntry = 0; directoryEntry < 512; directoryEntry += 32){		
		// if the directory is empty, skip
		if (dir[directoryEntry] == '\0'){
			continue;
		}

		fileFound = 1;

		//compare the filename in dir with the filename that is set to delete, which are up to 6 chars long
		for(charIndex = 0; charIndex < 6; charIndex++){
			//if filename ends early, directory entry must also end or be null-padded
			if(filename[charIndex] == '\0'){
				if(dir[directoryEntry + charIndex] != '\0'){
					fileFound = 0;
				}
				break;
			}

			//if the characters are different then file was not in that directory
			if(dir[directoryEntry + charIndex] != filename[charIndex]){
				fileFound = 0;
				break;
			}
		}

		// if the filename matches the file in the directory, then delete the file
		if (fileFound){
			sectorOffset = directoryEntry + 6; //position of the first sector number

			//go through the sector nums that belong to the file 
			while(sectorOffset < directoryEntry + 32 && dir[sectorOffset] != '\0'){
				sector = dir[sectorOffset]; 
				map[sector] = 0; //set corresponding map byte to 0 for each sector so that the sector becomes available
				sectorOffset++; 
			}

			// set the first letter of the filename to null (essentially this marks the file as deleted)
			dir[directoryEntry] = '\0';

			// save updated map and directory back to the disk
			writeSector(map, 1);
			writeSector(dir, 2);
			return; 
		}
	}
}

void writeFile(char *buffer, char *filename, int numberOfSectors) {
	char map[512];
	char dir[512];
	int directoryEntry;
	int charIndex;
	int sector;
	int sectorOffset;
	int foundSlot;
	int entryFound;
	int sectorFound;
	int sectorIndex;


	// load map and directory into memory
	
	foundSlot = 0;
	entryFound = 0;
	readSector(map, 1);
	readSector(dir, 2);
	//look for a free directory entry
	for (directoryEntry = 0; directoryEntry < 512; directoryEntry += 32) {
		if (dir[directoryEntry] == '\0') {
			foundSlot = directoryEntry; 
			entryFound = 1;
			break;
		}
	}
	if (!entryFound) { //if there are no free directory entries, return
		return;
	}

	//for each char in the filename
	for (charIndex = 0; charIndex < 6; charIndex++) {
		dir[foundSlot + charIndex] = filename[charIndex]; //replace the directory entroes with each character of the filename
		if (filename[charIndex] == '\0') {  //when end of filename
			for (sectorOffset = charIndex + 1; sectorOffset < 6; sectorOffset++) {// for short filenames set the directory entries after the actual characters to null
				dir[foundSlot + sectorOffset] = '\0';
			}
			break;
		}
	}

	if (numberOfSectors > 26) { //number of sectors cannot go higher than 26
		numberOfSectors = 26;
	}

	//find free sectors up to  numberOfSectors
	for (sectorIndex = 0; sectorIndex < numberOfSectors; sectorIndex++) {
		sector = 0;
		sectorFound = 0;
		for (sectorOffset = 3; sectorOffset < 512; sectorOffset++) { //start at 3 because we dont want to overwrite bootloader
			if (map[sectorOffset] == 0) { //if the sector is free than we mark it as found
				sector = sectorOffset; 
				sectorFound = 1;
				break;
			}
		}
		if (!sectorFound) { //if there are no sectors available return
			return;
		}

		map[sector] = 0xFF;  //set sector as full
		dir[foundSlot + 6 + sectorIndex] = sector; //sets sector number to the directory entries sector list
		writeSector(buffer + sectorIndex * 512, sector); //write 512 bytes from the buffer holding the file to the sector
	}

	for (sectorOffset = 6 + numberOfSectors; sectorOffset < 32; sectorOffset++) { //fill in remaining bytes of the directory entry to 0
		dir[foundSlot + sectorOffset] = 0;
	}

	//write map and directory sectors back to disk
	writeSector(map, 1);
	writeSector(dir, 2);
}

void handleTimerInterrupt(int segment, int sp)
{
	int dataseg, i,j, s;
//        while(1){
//                printChar('T');
//                printChar('i');
//                printChar('c');
//                returnFromTimer(segment, sp);
//        }
	dataseg = setKernelDataSegment();

	for(i=0; i<8; i++)
	{
		// debug display
		putInMemory(0xb800, 60*2 + i*4, i+0x30);
		if(processActive[i] == 1)
		{
			putInMemory(0xb800, 60*2 + i*4, '1');
		}else
		{
			putInMemory(0xb800, 60*2 + i*4, '0');
		}
	}

	if(currentProcess != -1)
	{
		// save the outgoing stack pointer 
		processStackPointer[currentProcess] = sp;
	}

	s = currentProcess;

	// loop through 8 proccess' again in case shell didnt become an active process
	for(j = 0; j<8; j++)
	{
		// find the next active program
		s = s+1;
		if(s == 8)
		{
			s = 0;
		}

		if(processActive[s] == 1)
		{
			// update the current process
			currentProcess = s;

			// the first free segment is going to be 0x2000-0x2fff
			segment = (currentProcess+2)*0x1000;

			//update the stack pointer 
			sp = processStackPointer[currentProcess];
			break;
		}

// this is defunct since I swithced to a for loop instead
// but I wanted to keep it here in case we wanted to go back to a while loop later

		// if we made it here then we looped through all of processStack and found no acitve proccesses 
//		if(currentProcess == s)
//		{
//			break;
//		}

	}

	restoreDataSegment(dataseg);
	returnFromTimer(segment,sp);

}

/**
 * Author Brad
 */
void killProcess(int finished_pid)
{
	int dataseg, i;
	dataseg = setKernelDataSegment();

	if (finished_pid>=0 && finished_pid <= 7)
	{
		// wakes up any process that is waiting on finished pid	
		for (i = 0; i < 8; i++) { 
			if (processActive[i] == 2 && processWaitingOn[i] == finished_pid){
				processWaitingOn[i]=-1;
				processActive[i] = 1;
			}
		}

		processActive[finished_pid] = 0; // make process inactive

	}else{
		printString("pid should be between 0 and 7\r\n");
	}

	restoreDataSegment(dataseg);
}

/**
 * Author Brad
 */
void waitPid(int process_id){
	int dataseg;
	dataseg = setKernelDataSegment();

	// check for valid pid and 
	if (process_id>=0 && process_id <= 7 && 
		process_id != currentProcess && processActive[process_id] != 0)
	{
		// set current pid to waiting
		processActive[currentProcess] = 2;
		processWaitingOn[currentProcess] = process_id;
	
		while(processActive[currentProcess] == 2){
			// just wait, do nothing until terminate() or killProcess
			// set active process to 1 again
		}
	}

	restoreDataSegment(dataseg);
}

