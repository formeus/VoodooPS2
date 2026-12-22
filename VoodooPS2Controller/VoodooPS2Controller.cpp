// ... existing code ...
void ApplePS2Controller::handleInterrupt(bool watchdog)
{
    // Loop only while there is data currently on the input stream.
    bool wakePort[kPS2MuxMaxIdx] {};
    int maxIterations = 64; // Evita bucle infinito si el dispositivo se desconecta

    while (maxIterations-- > 0)
    {
        // while getting status and reading the port, no interrupts...
        bool enable = ml_set_interrupts_enabled(false);
        size_t port = kPS2KbdIdx;
        IODelay(kDataDelay);
        UInt8 status = inb(kCommandPort);
      
        if (status == 0xFF || !(status & kOutputReady))
        {
            // Bus desconectado (0xFF) o sin datos disponibles
            ml_set_interrupts_enabled(enable);
            break;
        }
        
#if WATCHDOG_TIMER
// ... existing code ...
void ApplePS2Controller::handleInterrupt(bool watchdog)
{
    // Loop only while there is data currently on the input stream.
    
    UInt8 status;
    size_t port;
    int maxIterations = 64; // Evita bucle infinito si el dispositivo se desconecta
    IODelay(kDataDelay);
    while (maxIterations-- > 0 && (status = inb(kCommandPort)) != 0xFF && (status & kOutputReady))
    {
#if WATCHDOG_TIMER
// ... existing code ...
void ApplePS2Controller::flushDataPort()
{
    UInt32 timeoutCounter = 1000;
    UInt8 status;
    while (timeoutCounter-- > 0 && (status = inb(kCommandPort)) != 0xFF && (status & kOutputReady))
    {
        IODelay(kDataDelay);
        inb(kDataPort);
        IODelay(kDataDelay);
    }
}
// ... existing code ...
      case kPS2C_FlushDataPort:
      {
        request->commands[index].inOrOut32 = 0;
        UInt32 timeoutCounter = 1000;
        UInt8 status;
        while (timeoutCounter-- > 0 && (status = inb(kCommandPort)) != 0xFF && (status & kOutputReady))
        {
            ++request->commands[index].inOrOut32;
            IODelay(kDataDelay);
            inb(kDataPort);
            IODelay(kDataDelay);
        }
        break;
      }
// ... existing code ...
void ApplePS2Controller::writeDataPort(UInt8 byte)
{
  //
  // Block until room in the controller's input buffer is available, then
  // write the given byte to the Data Port.
  //
  // This method should only be dispatched from our single-threaded work loop.
  //

  UInt32 timeoutCounter = 20000;
  UInt8 status;
  while (timeoutCounter-- > 0 && (status = inb(kCommandPort)) != 0xFF && (status & kInputBusy))
      IODelay(kDataDelay);
  if (timeoutCounter == 0 || status == 0xFF)
      return; // Aborta para no congelar el kernel si se desconectó el teclado
  IODelay(kDataDelay);
  outb(kDataPort, byte);
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

void ApplePS2Controller::writeCommandPort(UInt8 byte)
{
  //
  // Block until room in the controller's input buffer is available, then
  // write the given byte to the Command Port.
  //
  // This method should only be dispatched from our single-threaded work loop.
  //

  UInt32 timeoutCounter = 20000;
  UInt8 status;
  while (timeoutCounter-- > 0 && (status = inb(kCommandPort)) != 0xFF && (status & kInputBusy))
      IODelay(kDataDelay);
  if (timeoutCounter == 0 || status == 0xFF)
      return; // Aborta para no congelar el kernel si se desconectó el teclado
  IODelay(kDataDelay);
  outb(kCommandPort, byte);
}
// ... existing code ...
