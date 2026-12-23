# Let's get servin'!

This is a project to learn network basics, system programming, and client/server architecture. Security will be the added to the system - but not like soon so be cool. I hope for the file server to be the launching point for further server development. In my head, we start with a file server then move on to http server. How bold can we get? Is a display server too far? I don't think so. I want to pry and poke at these server types and see what makes them tick, what pattererns move between them and what sets them apart.

## File Share
File Share is the system of applications and services that facilitate the transfer of files from one _server_ to any _client_. 

### Arcitecture
Components
- fs_share
- fs_request

## fs_share
This is the file server. Launching this in a directory will allow a client to request any files located here.
It will try to send any file in that directory over the network so again, be cool about it.

#### Arguments and Flags
There are no arguments or flags for the server.

#### Interface
Navigate to desired directory. 
Launch with ./fs_share


## fs_request
This is the client. 

#### Arguments and Flags
It requests resources from the server at `<target_file URL>` and saves them to `<destination>`.
- Launch with ./fs_request
- first argument is the target file URL
- Second argument is the destination name
    - This will also dictate what the file is saved as.

#### Interface
Example
`$ ./fs_request <target_file URL> <destination>`




### Issues
- Not in the least bit secure.
- No error handeling past the program crashing out
- Needs optional arguments. At least the ability to rename requested file on client side.
- The README is crap. Who writes this drivel. 
- Need to consider multi-request situations. Can we take advantage of threads?
- create and add some sort of standard for file headers. Something like file name and brief discription at the top...
