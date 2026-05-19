function success = Bistim_ArmStimulator(serialPortObj)
% Bistim_ArmStimulator
%
% Put Bistim in 'online' mode to be able to trgger a pulse
% 
% - Input arguments
%   serialPortObj - MATLAB object to communicate with a port. See 'help serial'
%
% - Output arguments
%   success - 1 if all ok, 0 if there is a problem
%
% - Example:
%   success = Bistim_ArmStimulator(serialPortObj)
%
% - Development
%   02.10.2008, Implemented by Arman
%
%   6/7/2017, Daniel Tanis
%     Removed all calls to fread, except in getCoilTemp. Due to occasional error on fread
%     caused by a spurious buffer clearing with the TimerFcn, "Bistim_MaintainCommunication"
%
%
% - Download page
%   http://www.psych.usyd.edu.au/tmslab/rapid2andrept.html

% Let's start
success = 0;

% if there is any leftover in the communication buffer, clear it up
% if serialPortObj.BytesAvailable
%     out = fread(serialPortObj, serialPortObj.BytesAvailable);
%     %char(out)
% end

% Arm the stimulator by sending 'EBx' command
fprintf(serialPortObj, 'EBx');

% Wait for the response from the stimulator. 
% If it takes more than a second for the stimulator to respond, ignore it
tic; elapsed = 0.0;
while ~serialPortObj.BytesAvailable && elapsed < 1
    elapsed = toc;
end

% Read the response from the stimulator if any
% if serialPortObj.BytesAvailable > 0
%     out = fread(serialPortObj, serialPortObj.BytesAvailable);
%     %char(out)
% end

success = 1;
