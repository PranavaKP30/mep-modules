classdef BiStimControl < handle
   %This object controls the MAGSTIM BiStim ctimulators via a serial COM
   %port. This object can control stimulators in both single and bistim
   %mode
    
   properties
       port = '';
       mode = 'BiStim';
       serialPortObj = [];
       
       IsConnected = false;
       HasError = false;
       ConnectionError = [];
       
   end 
   
   methods
       %initialization:
       function h = BiStimControl(ComPort, mode)
           %modes can be "Bistim" and "Singlestim"
           
           if strcmpi(mode, 'Bistim')
               %mode is set to Bistim
           else
               %other mode(s) not yet supported:
               error('Currently stimulators can only be operated in Bistim mode.');
           end
           
           h.port = ComPort;
           h.mode = mode;
       end
       
       function success = connect(h)
           %This function connects with the stimulator(s)
           success = 0;
           
           try
           
           h.serialPortObj = serial(h.port, 'BaudRate', 9600, 'DataBits', 8, 'StopBits', 1, 'Parity', 'none', 'FlowControl', 'none', 'Terminator', '?');
           h.serialPortObj.TimerPeriod = 0.5; % period of executing the callback function in sec
           fopen(h.serialPortObj);
           h.serialPortObj.TimerFcn = {'Bistim_MaintainCommunication'};
           
           h.disarm;
           
           %set defaults:
           h.setA(0);
           h.setB(0);
           h.setInterval(1);
           
           h.IsConnected = true;
           
           success = 1;
           
           catch ME
               h.ConnectionError = ME;
               h.HasError = true;
               warning('BiStim control reported an error in attempting to establish connection');
               
               %try to disconnect. This will fail if the connection was
               %never established:
               try
                   fclose(h.serialPortObj);
                   delete(h.serialPortObj);
               end
           end

       end
       
       function disconnect(h)
           %disable serial communications:
           
           if ~h.IsConnected
               return
           end
           
           h.disarm;
           
           fclose(h.serialPortObj);
           delete(h.serialPortObj);
           
           h.IsConnected = false;
           
       end
       
       
       function disarm(h)
          %This function disarms the stimulator
          
          if h.IsConnected
          
              Bistim_DisarmStimulator(h.serialPortObj);
           
          end
       end
       
       function arm(h)
           %this arms the stimulator:
           if h.IsConnected
               Bistim_ArmStimulator(h.serialPortObj);
           end
       end
       
       function sendTrigger(h)
          %Fire the stimulators with the given settings:
          
          if ~h.IsConnected
              return
          end
          
          Bistim_TriggerPulse(h.serialPortObj, 1);
           
       end
       
       function setA(h, level)
            %This function sets the Stim pulse A power level
            %level is a percentage 0 to 100%
            if h.IsConnected
            if ~isnumeric(level)
                level = 0;
            end
            
            if level < 0 || level > 100
                error('Invalid stimulation level');
            end
            
            Bistim_SetPowerLevel_A(h.serialPortObj, level, 1);   
            end
       end
       
       function setB(h, level)
            %This function sets the Stim pulse B power level
            %level is a percentage 0 to 100%
            if h.IsConnected
            if ~isnumeric(level)
                level = 0;
            end
            
            if level < 0 || level > 100
                error('Invalid stimulation level');
            end
            
            Bistim_SetPowerLevel_B(h.serialPortObj, level, 1);     
            end
       end
       
       function setInterval(h, interval)
           %This function sets the inter-pulse interval of the stimulators,
           %in ms. Min of 0 (simultaneous pulse), max of 999
           if h.IsConnected
           if ~isnumeric(interval)
               interval = 1;
           end
           
           if interval < 0 || interval > 999
               error('Invalid interval amount');
           end
           
           Bistim_SetPulseInterval(h.serialPortObj, interval, 1);
           end
       end
       
   end
end