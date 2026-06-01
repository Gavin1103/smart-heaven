# Integration analysis
This is an analysis of the operation of the parking sign and the parking bay and how to best integrate them together. The main aim is to integrate both so that they dont interfere with each other by for example one having to wait on another before being able to function.

## Logic
Default:
1. default is all bays empty, with all leds on green. sign will show the message free until it receives a number from the backend
2. once a car is parked on a bay the sensor sends a signal to the esp.
3. esp changes light of that bay to indicate a occupied space (red)
4. esp sends occupied space to the backend.
5. esp receives remaining number of free bays.
6. displays number on sign.
7. waits until 2 is triggered again. 

If a car triggers a sensor during the default process the current cycle will finish before sending a new message to adjust for the new car. 