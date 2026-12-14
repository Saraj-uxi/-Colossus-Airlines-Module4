\# Colossus Airlines Reservation System - Module 4



\## Problem Statement



In Module 3, I created a reservation system for Colossus Airlines. One problem with the program was that every time I closed it, all the reservations were lost. The goal of this assignment was to fix that problem by using File I/O in C so that reservations would still be available after restarting the program.



\## Describe the Solution



I used a structure called Seat to store the seat number, passenger name and reservation status. I also created two functions called saveReservations() and loadReservations().



Whenever someone reserves or cancels a seat, the program updates a text file called reservations.txt. When the program starts again, it reads the file and loads the previous reservations.



I tested this by reserving seat number 5 under my name, closing the program and running it again. My reservation was still there.



\## Pros and Cons of my Solution



\### Pros



\- Reservations are saved automatically.

\- Customers cannot reserve an already booked seat.

\- Reservations can be canceled.

\- The program is simple to use.

\- Data is still available after restarting the program.



\### Cons



\- The program is limited to 12 seats.

\- The text file can be edited manually.

\- If the file is deleted, the reservations will be lost.

\- Passenger information is not encrypted.



\## Screenshots



\### Screenshot 1 - Making a Reservation



!\[Making a reservation](screenshot1.png)



\### Screenshot 2 - Loading Reservations After Restart



!\[Loading saved reservations](screenshot2.png)



\### Screenshot 3 - Checking the Saved Text File



!\[Saved reservation file](screenshot3.png)

