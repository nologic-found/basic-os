/* @author Cecilia, Bradley, Kaitlyn */
void enableInterrupts();
int syscall();
void dir();
void copy(char*, char*, char*) ;
void create(char *, char *);
void help();
void kill(int);
int mod(int, int);

int main(){
	char buffer[13312]; 	//stores file contents
	char filename1[7]; 	//stores 6 char filename and a null terminator
	char filename2[7]; 	//stores 6 char filename and a null terminator
	char user_input[100];   //stores command entered by user
	int i = 0;    		//loop counter for getting the filename from user_input
	int j = 0;		//loop counter for clearing arrays
	int pid = 0;
	int sectorsRead;	//tracks how many sectors were read

	char test[2]; 		// Testing if this works

	enableInterrupts();
	while(1){

		j = 0;
		while(j < 7){
			filename1[j] = '\0'; 	//clear filename array before each new command
			filename2[j] = '\0'; 	//clear filename array before each new command
			j++;
		}

		j = 0;
		while(j < 100){
			user_input[j] = '\0'; 	//clear user input array before each new command
			j++;
		}

		sectorsRead = 0; 	//reset sectorsRead
		test[0] = 13;		// fixing prints
		test[1] = '\0';

		syscall(0, test);  	//set cursor position to beginning of line

		syscall(0, "SHELL:>"); 	//print shell prompt
		syscall(1, user_input); //reads the command entered by user


		//checks if the user entered 'type' command
		if( user_input[0] == 't' && user_input[1] == 'y' &&
			user_input[2] == 'p' && user_input[3] == 'e' && 
		   (user_input[4] == ' '|| user_input[4] == '\0')) {

			i = 0;		//reset counter

			// copy up to 6 chars of the filename from user input
			while(i < 6 && user_input[i+5] != '\0'){
				filename1[i] = user_input[i+5];
				i++;
			}

			filename1[i] = '\0';  //add null terminator to filename

			// make sure filename contains exacly 6 chars
			// if(user_input[11] != '\0' || user_input[10] == '\0'){
			// 	syscall(0, "File not found. Filename must be the first 6 characters of the file. \r\n");
			// }

			// else{
				//read the file that user entered into buffer
				syscall(3, filename1, buffer, &sectorsRead);

				// checks if the file was successfully read, if so than display its contents
				if(sectorsRead > 0){
					syscall(0, buffer);
					syscall(0, "\r\n");
				}

				// error if file wasn't found
				else {
			  		syscall(0, "File not found.\r\n");
				}
			// }
		}

		//checks whether user entered "exec" command
		/**
		 * This is the exec blocking (execb ). User won't be able interact with shell,
		 * for non blocking, use regular (exec)
		 *
		 */
		else if(user_input[0] == 'e' && user_input[1] == 'x' && 
				user_input[2] == 'e' && user_input[3] == 'c' && user_input[4] == 'b' &&
			   (user_input[5] == ' ' || user_input[5] == '\0' )){

			i = 0; 	//reset counter
			pid = 0; // will save the pid of launched program

			// copy up to 6 chars of filename from user input
			while(i < 6 && user_input[i+6] != '\0'){
				filename1[i] = user_input[i+6];
				i++;
			}

			filename1[i] = '\0'; 	//add null terminator to filename

			//make sure filename contains exactly 6 chars
			// if(user_input[12] != '\0' || user_input[11] == '\0'){
			// 	syscall(0, "File not found. Filename must be the first 6 characters of the file. \r\n");
			// }

			// else{
				//read the program  that user entered into buffer
				syscall(3, filename1, buffer, &sectorsRead);

				// checks if program was found, if so then executes program
				if(sectorsRead > 0){
					syscall(4, filename1, &pid, 0); // execute and save pid
					syscall(10, pid, 0, 0); // wait on program
				}

				// error if program not found
				else {
			  		syscall(0, "File not found.\r\n");
				}
			// }

		}
	
		else if(user_input[0] == 'e' && user_input[1] == 'x' && 
				user_input[2] == 'e' && user_input[3] == 'c' && 
			   (user_input[4] == ' ' || user_input[4] == '\0' )){

			i = 0; 	//reset counter

			// copy up to 6 chars of filename from user input
			while(i < 6 && user_input[i+5] != '\0'){
				filename1[i] = user_input[i+5];
				i++;
			}

			filename1[i] = '\0'; 	//add null terminator to filename

			//make sure filename contains exactly 6 chars
			// if(user_input[11] != '\0' || user_input[10] == '\0'){
			// 	syscall(0, "File not found. Filename must be the first 6 characters of the file. \r\n");
			// }

			// else{
				//read the program  that user entered into buffer
				syscall(3, filename1, buffer, &sectorsRead);

				// checks if program was found, if so then executes program
				if(sectorsRead > 0){
					syscall(4, filename1, &pid, 0); // execute and save pid
				}

				// error if program not found
				else {
			  		syscall(0, "File not found.\r\n");
				}
			//}

		}
		else if (user_input[0] == 'd' && user_input[1] == 'i' && 
				 user_input[2] == 'r' && (user_input[3] == ' ' || user_input[3] == '\0')){
			dir();
		}

		else if (user_input[0] == 'c' && user_input[1] == 'o' && 
				 user_input[2] == 'p' && user_input[3] == 'y' &&
			 	(user_input[4] == ' ' || user_input[4] == '\0')){
			
			j = 5; /* Start after "copy "*/
			while (user_input[j] == ' ')
			{
				j++;
			}

			/* copy up to 6 characters for the source filename */
			i = 0;
			while (i < 6 && user_input[j] != '\0' && user_input[j] != ' ' &&
			       user_input[j] != '\n' && user_input[j] != '\r')
			{
				filename1[i] = user_input[j];
				i++;
				j++;
			}
			filename1[i] = '\0';

			/* skip any characters past 6 in filename1*/
			while (user_input[j] != '\0' && user_input[j] != ' ' &&
			       user_input[j] != '\n' && user_input[j] != '\r')
			{
				j++;
			}
			/*skip spaces before filename2 */
			while (user_input[j] == ' ')
			{
				j++;
			}

			/* same empty character parsing, but for filename2*/
			i = 0;
			while (i < 6 && user_input[j] != '\0' && user_input[j] != ' ' &&
			       user_input[j] != '\n' && user_input[j] != '\r')
			{
				filename2[i] = user_input[j];
				i++;
				j++;
			}
			filename2[i] = '\0';

			copy(filename1, filename2, buffer);
		}

		else if (user_input[0] == 'c' && user_input[1] == 'r' &&
		         user_input[2] == 'e' && user_input[3] == 'a' &&
		         user_input[4] == 't' && user_input[5] == 'e' &&
		         (user_input[6] == ' ' || user_input[6] == '\0'))
		{
			/* Start after "create " and skip any extra spaces before the filename */
			j = 7;
			while (user_input[j] == ' ')
			{
				j++;
			}

			/* Copy up to 6 characters for the new file's name */
			i = 0;
			while (i < 6 && user_input[j] != '\0' && user_input[j] != ' ')
			{
				filename1[i] = user_input[j];
				i++;
				j++;
			}
			filename1[i] = '\0';

			/* Execute the create command (validates empty filename inside create) */
			create(filename1, buffer);
		}

		else if (user_input[0] == 'h' && user_input[1] == 'e' && 
				 user_input[2] == 'l' && user_input[3] == 'p' && 
				(user_input[4] == ' ' || user_input[4] == '\0')){
			help();
		}

		else if (user_input[0] == 'k' && user_input[1] == 'i' && 
				 user_input[2] == 'l' && user_input[3] == 'l' && 
				(user_input[4] == ' ' || user_input[4] == '\0')){

			/* Start after "kill " and skip any extra spaces before the the process id*/
			j = 5;
			while (user_input[j] == ' ')
			{
				j++;
			}
			
			/* check for the specific range of pid allowed and
			   makes sure that char right after space is null terminator or space
			*/
			if (user_input[j]>= '0' && user_input[j] <= '7' && 
			   (user_input[j+1] == '\0' || user_input[j+1] == ' '))
			{
				pid = user_input[j]-'0'; // converts char to int (for 0: 48-48 ... for 7: 55-48)
				kill(pid);
			}
			else{
				syscall(0, "pid should be between 0 and 7\r\n",0, 0);
			}
		}

		else if (user_input[0] == 'd' && user_input[1] == 'e' && 
				 user_input[2] == 'l' && (user_input[3] == ' ' || user_input[3] == '\0')){

			i = 0;		//reset counter

			// copy up to 6 chars of the filename from user input
			while(i < 6 && user_input[i+4] != '\0'){
				filename1[i] = user_input[i+4];
				i++;
			}

			filename1[i] = '\0';  //add null terminator to filename

			// make sure filename contains exacly 6 chars
			// if(user_input[10] != '\0' || user_input[9] == '\0'){
			// 	syscall(0, "File not found. Filename must be the first 6 characters of the file. \r\n");
			// }

			// else {
				//read the file that user entered into buffer
				syscall(7, filename1, 0, 0);

			// }
		}

		//runs if command is not recognized by the shell
	else {

		syscall(0, "\r\n Command not found. \r\n");
		}

	}
 return 0;
}

void dir(){
	char buffer[512]; // create the buffer
	char files[13312]; // create the file names buffer
	char numBuff[10]; // temp buffer to hold digits

	int i = 0; // loop var
	int j; // nested loop var#1
	int k; // nested loop var#2
	int z; // nested loop var#3

	int filesCount = 0; // count for the inserting the file names
	int sectorsCount = 0; // count the sectors after the name
	int fileSize;	// track the size of the file
	int numDigits;	// track how many digits are in the file to display one character at a time l

	// do read sector, read into buffer, read sector2
	syscall(2, buffer, 2);

	// Read through the whole sector to create the file names
	for(i = 0; i<512; i+=32){
		// check if the file was deleted and skip this if it was
		if(buffer[i] == '\0')
		{
			continue;
		}

		// add an indent
		for(k = 0; k < 5 ; k++){
			files[filesCount] = ' ';
			filesCount++;
		}

		// read the filename into the files buffer
		for(j = 0; j < 6; j++){

			// if its a null character (LOOKING AT YOU SHELL) then skip to end
			if(buffer[i+j] == '\0'){
				// if its also the first character then just skip everything
				if(j == 0){
					j = 6;
				}else{
					j = 5;
				}
			}

			// if its the end of the filename then add a newline
			if(j == 5){

				// if there is a character then add the last character
				if(buffer[i+j] != '\0'){
					files[filesCount] = buffer[i+j];
					filesCount++;
				}

				// attach 'size: '
				files[filesCount] = ' ';
				files[filesCount+1] = 's';
				files[filesCount+2] = 'i';
				files[filesCount+3] = 'z';
				files[filesCount+4] = 'e';
				files[filesCount+5] = ':';
				files[filesCount+6] = ' ';
				filesCount+=7;


				// reset sectorCount
				sectorsCount = 0;
				for(z = 6; z<32; z++){
					if(buffer[i+z] == '\0'){
						break;
					}
					sectorsCount++;
				}

				// find the file size
				fileSize = sectorsCount * 512;
				// reset numDigits
				numDigits = 0;

				// default case but lwk should never happen
				if(fileSize == 0){
					files[filesCount] = '0';
					filesCount++;

				// start extracting numbers
				}else{
					while(fileSize > 0){
						// take the last digit of the fileSize and turn it into printable ASCII until we have every digit
						numBuff[numDigits] = mod(fileSize, 10) + '0';
						fileSize = fileSize / 10;
						numDigits++;
					}

					// write into files
					while(numDigits > 0){
						numDigits--; // we start beyond the loop so we have to step back into the right place
						files[filesCount] = numBuff[numDigits];
						filesCount++;
					}
				}

				// add the word ' bytes'
				files[filesCount] = ' ';
				files[filesCount+1] = 'b';
				files[filesCount+2] = 'y';
				files[filesCount+3] = 't';
				files[filesCount+4] = 'e';
				files[filesCount+5] = 's';
				filesCount+=6;

				// now add newline
				files[filesCount] = '\n';
				files[filesCount+1] = '\r';
				filesCount+=2;


			}else if(j != 6){

				// should be normal part of a name here
				files[filesCount] = buffer[i+j];
				filesCount++;
			}

		}
	}

	// end any printing from here on out
	files[filesCount] = '\0';

	// print the file names
	syscall(0, files);

}

void copy(char *filename1, char *filename2, char *buffer){
	int sectorsRead = 0;

	if (filename1[0] == '\0' || filename2[0] == '\0')
	{
		syscall(0, "Usage: copy <filename1> <filename2>\r\n", 0, 0);
		return;
	}

	syscall(3,filename1, buffer, &sectorsRead); /* readfile */

	if (sectorsRead > 0)
	{
		syscall(8, buffer, filename2, sectorsRead); /* writefile*/

	}
	else
	{
		syscall(0, "File not found.\r\n", 0, 0);
	}
}

void create(char *filename, char *buffer)
{
	char line[80]; /* holds one line of keyboard input at a time */
	int i = 0;   /* general loop counter */
	int j = 0;  /* index for clearing and reading line */
	int bufferLength = 0; /* total bytes currently stored in buffer */
	int sectors = 0; /* number of 512-byte sectors needed on disk */

	/* alert user if there is no filename given */
	if (filename[0] == '\0')
	{
		syscall(0, "Usage: create <filename>\r\n", 0, 0);
		return;
	}

	/* Keep prompting for lines until the user enters an empty line */
	while (1)
	{
		/* Clear line buffer before reading new input */
		j = 0;
		while (j < 80)
		{
			line[j] = '\0';
			j++;
		}

		syscall(0, "> ", 0, 0);
		syscall(1, line, 0, 0);

		/* exit out when user type enter on  an empty line */
		if (line[0] == '\0')
		{
			break;
		}

		/* copy the line into buffer, but leave space for \r, \n, and \0 */
		j = 0;
		while (line[j] != '\0' && bufferLength < 13309)
		{
			buffer[bufferLength] = line[j];
			bufferLength++;
			j++;
		}

		/* append \r\n since readString terminates the line with \0 */
		if (bufferLength < 13310)
		{
			buffer[bufferLength] = '\r';
			bufferLength++;
			buffer[bufferLength] = '\n';
			bufferLength++;
		}
	}

	/* count how many sectors are needed wihtout division
	* division has caused a undefined symbol: idiv error before.
	*/
	sectors = 1;
	i = bufferLength;
	while (i >= 512)
	{
		i = i - 512;
		sectors++;
	}

	/* make sure to not go over the directory maximum reference sector number*/
	if (sectors > 26)
	{
		sectors = 26;
	}

	/* fill remainder of the last sector */
	for (i = bufferLength; i < sectors * 512; i++)
	{
		buffer[i] = '\0';
	}

	/* writes file*/
	syscall(8, buffer, filename, sectors);
}

void help()
{
	syscall(0, "List of commands:\r\n", 0, 0);
	syscall(0, "\tdir                 - List all files in directory\r\n", 0, 0);
	syscall(0, "\ttype <file>         - Print contents of a file\r\n", 0, 0);
	syscall(0, "\tdel <file>          - Delete a file from disk\r\n", 0, 0);
	syscall(0, "\texec <file>         - Load and run a program\r\n", 0, 0);
	syscall(0, "\texecb <file>        - Load and run a program, but will wait for process to end first\r\n", 0, 0);
	syscall(0, "\tcreate <file>       - Create a new text file\r\n", 0, 0);
	syscall(0, "\tcopy <src> <dest>   - Copy a file to a new file\r\n", 0, 0);
	syscall(0, "\tkill <number>       - Kill process\r\n", 0, 0);
	syscall(0, "\thelp                - Display this list of commands\r\n", 0, 0);
}

void kill(int process_id)
{
	// killProcess
	syscall(9, process_id, 0,0);
}

int mod(int a, int b){
	return a - (a/b) * b;
}
