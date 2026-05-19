function Bistim_Delay(delayInMilliseconds, serialPortObj)
% Bistim_Delay
%
% Introduces a delay without interrupting communication with the stimulator
% 
% - Input arguments
%   delayInMilliseconds - the length of delay in milliseconds
%   serialPortObj - MATLAB object used for communicating with a serial port. See 'help serial'
%
% - Output arguments
%   success - 1 if all ok, 0 if there is a problem
%
% - Example:
%   success = Bistim_ArmStimulator(200, serialPortObj)
%
% - Development
%   08.12.2009, Implemented by Arman
%
%   6/7/2017, Daniel Tanis
%     Removed all calls to fread, except in getCoilTemp. Due to occasional error on fread
%     caused by a spurious buffer clearing with the TimerFcn, "Bistim_MaintainCommunication"
%
%
% - Download page
%   http://www.psych.usyd.edu.au/tmslab/rapid2andrept.html

% Let's start
delayInSeconds = delayInMilliseconds/1000.0;
nextHundredth = 0;

tic; elapsed = 0.0;
while elapsed <= delayInSeconds
    elapsed = toc;
    % Let's maintain communication with the stimulator every 
    % 100 ms or else it will go into disarmed mode because Matlab can 
    % allocate all resources to this loop and not run the callback function
    if floor(elapsed / 0.1) > nextHundredth
        fprintf(serialPortObj, 'Q@n');
        nextHundredth = nextHundredth + 1;
    end
end
