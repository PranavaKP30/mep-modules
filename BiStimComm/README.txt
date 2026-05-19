MAGSTIM BISTIM SERIAL CONTROL README
Written: 6/7/2017, Daniel Tanis

About:
The files that accompany this readme allow for MATLAB control of MAGSTIM BiStim Stimulators.
These .m files were originally developed at the TMS Laboratory in the School of Psychology,
University of Sydney, Australia, by Arman Abrahamyan. Some of the original download links in
the m-files are broken, however downloads for serial control of the Magstim Rapid can be found
here:
	http://www.psych.usyd.edu.au/tmslab/rapid2andrept.html

This readme was added to the library ex-post-facto. This library has been further modified by Daniel Tanis at Northeastern University in conjunction with Rutgers University to correct
bugs and provide better control of BiStim units.


Revisions:

 - Created: circa Sept 2008, Arman Abrahamyan @ University of Sidney
 
 - 6/7/2017, Daniel Tanis, @ Northeastern University
    removed all calls to fread, except in getCoilTemp. Due to occasional error on fread
    caused by a spurious buffer clearing with the TimerFcn, "Bistim_MaintainCommunication"
    The fread was never actually utilized to read data, except in getCoilTemperature, so
    removing the fread calls does not affect performance 



Implementation:
This library controls the MAGSTIM via MATLAB serial control, with 8 data bits. A list of
commands can be found below. A full discussion of control can be found in the accompanying 
Serial Control of BiStim.pdf. (This PDF was recieved in communication with MAGSTIM)




Commands:

	Decimal   |  HEX   |   ASCII  |   Description
	-----------------------------------------------------------------------
		  |	   |	      |
	64	  |   40   |   	@     | Set PowerLevel A. Follow by powerHundreds,
		  |	   |	      |	  powerTens, and powerUnits, as well as
		  |	   |	      |	  an inverted checksum.
		  |	   |	      |
	65	  |   41   |   	A     | Set PowerLevel B. Follow by powerHundreds,
		  |	   |	      |	  powerTens, and powerUnits, as well as
		  |	   |	      |	  an inverted checksum.
		  |	   |	      |
	66	  |   42   |   	B     | Set InterPulse Interval. Follow by intervalHundreds,
		  |	   |	      |	  intervalTens, and intervalUnits, as well as
		  |	   |	      |	  an inverted checksum.
		  |	   |	      |
	81 64 110 |51 40 6E|   	Q@n   | Enable remote control. Must be sent at least
		  |	   |	      |	  once per second to maintain remote control,
		  |	   |	      |	  suggested once every 500ms
		  |	   |	      |
	82 64 109 |52 40 6D|   	R@m   | Disable remote control
		  |	   |	      |	  
		  |	   |	      |	  
		  |	   |	      |
	          |        |   	EBx   | Arm stimulator
		  |	   |	      |	  
		  |	   |	      |	
		  |	   |	      |
	          |        |   	EAy   | Disarm stimulator
		  |	   |	      |	  
		  |	   |	      |	
	70 64 121 |46 40 79|   	F@y   | Get coil temperature. Returns 70 followed by
		  |	   |	      |	  tempHundreds, tempTens, tempUnits for Coil 1
		  |	   |	      |	  and again for Coil 2 (BiStim only)
		  |	   |	      |
	74 64 117 |4A 40 75|   	J@u   | Get current settings. Returns 74, followed by
		  |	   |	      |	  instrument status code, then PowerA (100,10,1)
		  |	   |	      |	  and PowerB (BiStim only)


Bugs:

   none so far (fingers crossed!)