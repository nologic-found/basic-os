void enableInterrupts();


// running exec on this program will freeze because we are not
// calling syscall(5)-terminate to restore the shell. 
// tstpr2 will work 
main(){
	enableInterrupts();
	syscall(0,"tstpr1 is working!\r\n");
	while(1);

}
