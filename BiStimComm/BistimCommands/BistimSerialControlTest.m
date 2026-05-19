%Set up serial port control of stimulator

serialPortObj = serial('COM4', 'BaudRate', 9600, 'DataBits', 8, 'StopBits', 1, 'Parity', 'none', 'FlowControl', 'none', 'Terminator', '?');
serialPortObj.TimerPeriod = 0.5; % period of executing the callback function in sec
fopen(serialPortObj);
serialPortObj.TimerFcn = {'Bistim_MaintainCommunication'};

% Define Trial Variables

N = 5; % Number of Total Stimuli
powerLevel_A = 70; % Starting Power Level of First Pulse
powerLevel_B = 40; % Starting Power Level of Paired Pulse
timeBetweenStims = 4.1; % Time between stims. 

% Initialize Stimulator

Bistim_Delay(150, serialPortObj);
Bistim_SetPowerLevel_A(serialPortObj, 0, 1);
Bistim_SetPowerLevel_B(serialPortObj, 0, 1);
Bistim_SetPulseInterval(serialPortObj, 100, 1);
pause(.52);
% Bistim_ArmStimulator(serialPortObj);
pause(.52);
Bistim_SetPowerLevel_A(serialPortObj, powerLevel_A, 1)
pause(.52);
Bistim_SetPowerLevel_B(serialPortObj, powerLevel_B, 1)
% pause(2);

% Begin Block Loop
fclose(serialPortObj);
delete(serialPortObj);
return

counter = 0;
for ii = 1:N
tic  
    if counter == 1;
       powerLevel_A = powerLevel_A - 10;
       counter = 0;
    end
    
    counter = counter + 1;
    
Bistim_SetPowerLevel_A(serialPortObj, powerLevel_A, 1);
pause(1);
Bistim_SetPowerLevel_B(serialPortObj, powerLevel_A/2, 1);
pause(1);

Bistim_TriggerPulse(serialPortObj, 1);

pause(timeBetweenStims - 2);
toc
end

% Close connection between computer and stimulator.

Bistim_SetPowerLevel_A(serialPortObj, 0, 1);
Bistim_SetPowerLevel_B(serialPortObj, 0, 1);
Bistim_DisarmStimulator(serialPortObj);
fclose(serialPortObj);
delete(serialPortObj);