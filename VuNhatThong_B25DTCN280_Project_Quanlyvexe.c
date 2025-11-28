#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct{
    char name[50];
    char address[100];
} Location;

typedef struct{
    char tripId[20];
    Location departure;
    Location destination;
    char date[20];
    int totalSeats;
    int bookedSeats;
} Trip;

typedef struct{
    char name[50];
    char phone[15];
} Passenger;

typedef struct{
    char ticketId[20];
    char tripId[20];
    Passenger passenger;
    int seatNumber;
    double price;
    int paymentStatus;
    char date[20];
} Ticket;

void removeNewline(char *str){
    str[strcspn(str,"\n")] = 0;
}

int khongChuaSpace(char str[]){
    int len = strlen(str);
    int i;
    for( i = 0; i < len; i++){
        if(isspace(str[i])) return 0; 
    }
    return 1; 
}



int deTrong(char str[], int size){
    if(strlen(str) == 0) return 1;
    int i;
    for( i = 0; i < strlen(str); i++){
        if(!isspace(str[i])){
            return 0;
        }
    }
    return 1;
}

int checkDateSimple(char date[]){
    if(strlen(date)!=10){
        printf("Nhap dung format dd/mm/yyyy!\n");
        return 0;
    }
    if(date[2]!='/' || date[5]!='/'){
        printf("Nhap dung format dd/mm/yyyy!\n");
        return 0;
    }
    return 1;
}

void themChuyen(Trip trips[], int *tripCount){
    Trip c1;
    
    while(1){
    printf("Nhap ID xe: ");
    fgets(c1.tripId, sizeof(c1.tripId), stdin);
    removeNewline(c1.tripId);

    if(strlen(c1.tripId) == 0){
        printf("ID khong duoc de trong!\n");
        continue;
    }

    if(!khongChuaSpace(c1.tripId)){
        printf("ID khong duoc chua khoang trang!\n");
        continue;
    }

    int isDuplicate = 0;
    int i;
    for( i = 0; i < *tripCount; i++){
        if(strcmp(trips[i].tripId, c1.tripId) == 0){
            printf("ID da ton tai!\n");
            isDuplicate = 1;
            break;
        }
    }
    if(!isDuplicate) break;
}

    
    while(1){
        printf("Ten diem khoi hanh: ");
        fgets(c1.departure.name,50,stdin);
        removeNewline(c1.departure.name);
        if(!deTrong(c1.departure.name,50)){
            break;
        } else {
            printf("Ten diem khoi hanh khong hop le. Vui long nhap lai.\n");
        }
    }
    
    while(1){
        printf("Dia chi diem khoi hanh: ");
        fgets(c1.departure.address,100,stdin);
        removeNewline(c1.departure.address);
        if(!deTrong(c1.departure.address,50)){
            break;
        } else {
            printf("Dia chi diem khoi hanh khong hop le. Vui long nhap lai.\n");
        }
    }
    
    while(1){
        printf("Ten diem den: ");
        fgets(c1.destination.name,50,stdin);
        removeNewline(c1.destination.name);
        if(!deTrong(c1.destination.name,50)){
            break;
        } else {
            printf("Ten diem den khong hop le. Vui long nhap lai.\n");
        }
    }
    
    while(1){
        printf("Dia chi diem den: ");
        fgets(c1.destination.address,100,stdin);
        removeNewline(c1.destination.address);
        if(!deTrong(c1.destination.address,50)){
            break;
        } else {
            printf("Dia chi diem den khong hop le. Vui long nhap lai.\n");
        }
    }
    
    while(1){
        printf("Ngay di chuyen (dd/mm/yyyy): ");
        fgets(c1.date,20,stdin);
        removeNewline(c1.date);
        
        if(deTrong(c1.date, 20)){
            printf("Ngay khong duoc de trong.\n");
            continue;
        }
        if(checkDateSimple(c1.date)){
            break;
        } else {
            printf("Ngay khong hop le. Nhap lai theo dinh dang dd/mm/yyyy.\n");
        }
    }
    
   while(1){
    char buf[20];
    printf("Tong so ghe: ");
    fgets(buf, sizeof(buf), stdin);
    removeNewline(buf);

    if(strlen(buf) == 0){
        printf("Tong so ghe khong duoc de trong!\n");
        continue;
    }

    int hopLe = 1;
    int i;
    for( i = 0; i < strlen(buf); i++){
        if(buf[i] < '0' || buf[i] > '9'){
            hopLe = 0;
            break;
        }
    }

    if(!hopLe){
        printf("Tong so ghe chi duoc nhap so > 0!\n");
        continue;
    }

    c1.totalSeats = atoi(buf);

    if(c1.totalSeats <= 0){
        printf("So ghe phai > 0!\n");
        continue;
    }

    break;
}

    
    c1.bookedSeats=0;
    printf("Ghe da dat: ");
    int i;
    for( i=1;i<=c1.totalSeats;i++){
        printf("%d ",i);
    }
    printf("\n");
    
    trips[*tripCount]=c1;
    (*tripCount)++;
    printf("Them chuyen thanh cong!\n");
}

void updateTrip(Trip trips[], int nTrips){
    char id[20];
    int index = -1;
    while(1){
        printf("Nhap Trip ID can cap nhat: ");
        fgets(id, sizeof(id), stdin);
        removeNewline(id);
        if(deTrong(id, 20)) {
            printf("ID khong duoc de trong!\n");
            continue;
        }
        index = -1;
        int i;
        for( i = 0; i < nTrips; i++){
            if(strcmp(trips[i].tripId, id) == 0){
                index = i;
                break;
            }
        }
        if(index != -1) break;
        printf("Khong tim thay Trip ID!\n");
    }
    
    int choice;
    char s[150];
    int newSeats;
    while(1){
        printf("\n+------ CAP NHAT TRIP %s --------+\n", trips[index].tripId);
        printf("|1. Ten diem khoi hanh            |\n");
        printf("|2. Dia chi diem khoi hanh        |\n");
        printf("|3. Ten diem den                  |\n");
        printf("|4. Dia chi diem den              |\n");
        printf("|5. Ngay                          |\n");
        printf("|6. Tong so ghe                   |\n");
        printf("|0. Thoat                         |\n");
        printf("+---------------------------------+\n");
        printf("Nhap lua chon (0-6): ");
        if(scanf("%d", &choice) != 1){
            while(getchar()!='\n');
            printf("Loi! Chi duoc nhap tu 0 den 6.\n");
            continue;
        }
        while(getchar()!='\n');
        if(choice < 0 || choice > 6){
            printf("Loi! Chi duoc nhap tu 0 den 6.\n");
            continue;
        }
        if(choice == ' '){
        	printf("Loi! Khong duoc co khoang trang.\n");
        	continue;
        }
        if(choice == 0) break;
        
        switch(choice){
            case 1:
                while(1){
                    printf("Nhap ten diem khoi hanh moi: ");
                    fgets(s, sizeof(s), stdin);
                    removeNewline(s);
                    if(!deTrong(s, 50)){
                        strcpy(trips[index].departure.name, s);
                        break;
                    }
                    printf("Khong duoc de trong hoac chi chua khoang trang!\n");
                }
                break;
            case 2:
                while(1){
                    printf("Nhap dia chi diem khoi hanh moi: ");
                    fgets(s, sizeof(s), stdin);
                    removeNewline(s);
                    if(!deTrong(s, 100)){
                        strcpy(trips[index].departure.address, s);
                        break;
                    }
                    printf("Khong duoc de trong hoac chi chua khoang trang!\n");
                }
                break;
            case 3:
                while(1){
                    printf("Nhap ten diem den moi: ");
                    fgets(s, sizeof(s), stdin);
                    removeNewline(s);
                    if(!deTrong(s, 50)){
                        strcpy(trips[index].destination.name, s);
                        break;
                    }
                    printf("Khong duoc de trong hoac chi chua khoang trang!\n");
                }
                break;
            case 4:
                while(1){
                    printf("Nhap dia chi diem den moi: ");
                    fgets(s, sizeof(s), stdin);
                    removeNewline(s);
                    if(!deTrong(s, 100)){
                        strcpy(trips[index].destination.address, s);
                        break;
                    }
                    printf("Khong duoc de trong hoac chi chua khoang trang!\n");
                }
                break;
            case 5:
                while(1){
                    printf("Nhap ngay moi (dd/mm/yyyy): ");
                    fgets(s, sizeof(s), stdin);
                    removeNewline(s);
                    if(deTrong(s, 20)){
                        printf("Ngay khong duoc de trong!\n");
                        continue;
                    }
                    if(checkDateSimple(s)){
                        strcpy(trips[index].date, s);
                        break;
                    }
                    printf("Ngay khong hop le!\n");
                }
                break;
            case 6:
                while(1){
                    printf("Nhap tong so ghe moi: ");
                    if(scanf("%d", &newSeats) != 1){
                        while(getchar()!='\n');
                        printf("Nhap sai! Chi duoc nhap so.\n");
                        continue;
                    }
                    while(getchar()!='\n');
                    if(newSeats >= trips[index].bookedSeats){
                        trips[index].totalSeats = newSeats;
                        break;
                    }
                    printf("So ghe moi phai >= so ghe da dat (%d)\n", trips[index].bookedSeats);
                }
                break;
        }
    }
}

void buyTicket(Trip trips[], int nTrips, Ticket tickets[], int *nTickets){
    if(nTrips == 0){
        printf("Khong co chuyen xe!\n");
        return;
    }
    char id[20];
    int index = -1;
    while(1){
        printf("Ma chuyen xe: ");
        fgets(id,20,stdin);
        removeNewline(id);
        if(deTrong(id, 20)){
            printf("Id khong hop le!\n");
            continue;
        }
        index = -1;
        int i;
        for( i=0;i<nTrips;i++){
            if(strcmp(trips[i].tripId,id)==0){
                index = i;
                break;
            }
        }
        if(index == -1){
            printf("Khong tim thay chuyen!\n");
            continue;
        }
        if(trips[index].bookedSeats >= trips[index].totalSeats){
            printf("Het ghe! Khong the dat ve.\n");
            return;
        }
        break;
    }
    
    Ticket tk;
    strcpy(tk.tripId, id);
    
    while(1){
        printf("Ma ve: ");
        fgets(tk.ticketId,20,stdin);
        removeNewline(tk.ticketId);
        if(deTrong(tk.ticketId, 20)){
            printf("Ma ve khong hop le!\n");
            continue;
        }
        int trung = 0;
        int i;
        for( i=0;i<*nTickets;i++){
            if(strcmp(tickets[i].ticketId, tk.ticketId)==0){
                printf("Ma ve da ton tai!\n");
                trung = 1;
                break;
            }
        }
        if(trung) continue;
        break;
    }
    
    while(1){
        printf("Ten: ");
        fgets(tk.passenger.name,50,stdin);
        removeNewline(tk.passenger.name);
        if(deTrong(tk.passenger.name, 50)){
            printf("Ten khong duoc trong!\n");
            continue;
        }
        int hopLe = 1;
        int i;
        for( i=0;i<strlen(tk.passenger.name);i++){
            if(tk.passenger.name[i] >= '0' && tk.passenger.name[i] <= '9'){
                hopLe = 0;
                break;
            }
        }
        if(!hopLe){
            printf("Ten khong duoc chua so!\n");
            continue;
        }
        break;
    }
    
    while(1){
        printf("So dien thoai: ");
        fgets(tk.passenger.phone,15,stdin);
        removeNewline(tk.passenger.phone);
        if(deTrong(tk.passenger.phone, 15)){
            printf("SDT khong duoc de trong!\n");
            continue;
        }
        int hopLe = 1;
        int i;
        for(i=0;i<strlen(tk.passenger.phone);i++){
            if(isspace(tk.passenger.phone[i])) continue;
            if(!(tk.passenger.phone[i] >= '0' && tk.passenger.phone[i] <= '9')){
                hopLe = 0;
                break;
            }
        }
        if(!hopLe){
            printf("SDT chi duoc chua so!\n");
            continue;
        }
        int trung = 0;
        for(i=0;i<*nTickets;i++){
            if(strcmp(tickets[i].tripId, id)==0 &&
               strcmp(tickets[i].passenger.phone, tk.passenger.phone)==0){
                printf("SDT nay da ton tai trong chuyen nay!\n");
                trung = 1;
                break;
            }
        }
        if(trung) continue;
        break;
    }
    
    while(1){
        printf("Ngay (dd/mm/yyyy): ");
        fgets(tk.date,20,stdin);
        removeNewline(tk.date);
        
        if(deTrong(tk.date, 20)){
            printf("Ngay khong duoc de trong!\n");
            continue;
        }
        if(checkDateSimple(tk.date)) break;
    }
    
    tk.seatNumber = trips[index].bookedSeats + 1;
    tk.price = 100000;
    int payChoice;
    while(1){
        printf("Thanh toan:\n");
        printf("1. Thanh toan ngay\n");
        printf("2. Chua thanh toan\n");
        printf("Nhap lua chon (1-2): ");
        if(scanf("%d",&payChoice) != 1){
            while(getchar()!='\n');
            printf("Nhap sai! Vui long nhap 1 hoac 2.\n");
            continue;
        }
        while(getchar()!='\n');
        if(payChoice != 1 && payChoice != 2){
            printf("Chi duoc nhap 1 hoac 2.\n");
            continue;
        }
        break;
    }
    
    if(payChoice == 1)
        tk.paymentStatus = 1;
    else
        tk.paymentStatus = 0;
        
    tickets[*nTickets] = tk;
    (*nTickets)++;
    trips[index].bookedSeats++;
    printf("Dat ve thanh cong! Ghe so %d\n", tk.seatNumber);
    if(payChoice == 1)
        printf("Da thanh toan thanh cong!\n");
    else
        printf("Ve chua duoc thanh toan.\n");
}

void checkTicket(Ticket tickets[], int nTickets){
    if(nTickets == 0){
        printf("Chua co ve nao!\n");
        return;
    }
    int i;
    for( i = 0; i < nTickets; i++){
        printf("\n===== VE %d =====\n", i + 1);
        printf("Ticket ID : %s\n", tickets[i].ticketId);
        printf("Trip ID : %s\n", tickets[i].tripId);
        printf("Khach hang: %s\n", tickets[i].passenger.name);
        printf("SDT : %s\n", tickets[i].passenger.phone);
        printf("Ngay : %s\n", tickets[i].date);
        printf("So ghe : %d\n", tickets[i].seatNumber);
        printf("Gia ve : %.0lf\n", tickets[i].price);
        if(tickets[i].paymentStatus == 1){
            printf("Trang thai: Da thanh toan\n");
        } else {
            printf("Trang thai: Chua thanh toan (con no: %.0lf VND)\n", tickets[i].price);
        }
    }
}

void listTrips(Trip trips[], int nTrips){
    if(nTrips == 0){
        printf("Khong co chuyen xe de hien thi\n");
        return;
    }

    int pageSize = 10;
    int totalPages = (nTrips + pageSize - 1) / pageSize;
    int pageNumber = 1;
    char cmd[10];

    while(1){
        int start = (pageNumber - 1) * pageSize;
        int end = start + pageSize;
        if(end > nTrips) end = nTrips;
    
	printf("+--------------------------------------------------------------------------------------------------------------------+\n");
	printf("|                                        DANH SACH CHUYEN XE (Trang %d / %d)                                           |\n", pageNumber, totalPages);
	printf("+------------+------------------------------------------+------------------------------------------+-----------------+\n");
	printf("| Trip ID    | Noi khoi hanh                            | Noi den                                  | Ngay            |\n");
	printf("+------------+------------------------------------------+------------------------------------------+-----------------+\n");
int i;
for( i = start; i < end; i++){
    printf("| %-10s | %-40s | %-40s | %-7s      |\n",
           trips[i].tripId,
           trips[i].departure.name,
           trips[i].destination.name,
           trips[i].date
    );


    printf("| Ghe da dat: %-3d/%-3d                                                                                                |\n",
           trips[i].bookedSeats,
           trips[i].totalSeats
    );

	printf("+--------------------------------------------------------------------------------------------------------------------+\n");

}


     printf("Nhap 1 de tiep tuc trang tiep, 0 de ve menu: ");
        fgets(cmd, sizeof(cmd), stdin);
        removeNewline(cmd);

        if(strlen(cmd) == 0) continue;
        if(cmd[0] == '1'){
            if(pageNumber < totalPages){
                pageNumber++;
            } else {
                printf("Da la trang cuoi!\n");
            }
        } else if(cmd[0] == '0'){
            break; 
        } else {
            printf("Vui long nhap 1 hoac 0!\n");
        }
    }
}

void payTicket(Ticket tickets[], int nTickets){
    if(nTickets == 0){
        printf("Chua co ve nao de thanh toan!\n");
        return;
    }

    char idPay[20];
    printf("Nhap Ticket ID can thanh toan: ");
    fgets(idPay, sizeof(idPay), stdin);
    removeNewline(idPay);

    if(deTrong(idPay, 20)){
        printf("Ticket ID khong hop le!\n");
        return;
    }

    int idx = -1;
    int i;
    for(i = 0; i < nTickets; i++){
        if(strcmp(tickets[i].ticketId, idPay) == 0){
            idx = i;
            break;
        }
    }

    if(idx == -1){
        printf("Khong tim thay Ticket ID!\n");
        return;
    }

    if(tickets[idx].paymentStatus == 1){
        printf("Ve nay da duoc thanh toan truoc do roi!\n");
        return;
    }

    printf("\nThong tin ve:\n");
    printf("Ticket ID : %s\n", tickets[idx].ticketId);
    printf("Trip ID   : %s\n", tickets[idx].tripId);
    printf("Khach hang : %s\n", tickets[idx].passenger.name);
    printf("So dien thoai: %s\n", tickets[idx].passenger.phone);
    printf("So ghe    : %d\n", tickets[idx].seatNumber);
    printf("Gia ve    : %.0lf VND\n", tickets[idx].price);

    char confirm[10];
    while(1){
        printf("Xac nhan thanh toan? (y/n): ");
        fgets(confirm, sizeof(confirm), stdin);
        removeNewline(confirm);
        if(strlen(confirm) == 0) continue;
        if(confirm[0] == 'y' || confirm[0] == 'Y') break;
        if(confirm[0] == 'n' || confirm[0] == 'N'){
            printf("Huy thanh toan.\n");
            return;
        }
        printf("Nhap y hoac n!\n");
    }

    tickets[idx].paymentStatus = 1;
    printf("Thanh toan thanh cong cho ve %s! (%.0lf VND)\n", tickets[idx].ticketId, tickets[idx].price);
}



int main(){
	char choose[50];
    int choice;
    Trip trips[100];
    Ticket tickets[500];
    int nTrips=0, nTickets=0;
    do{
        printf("+------------------------------------------+\n");
        printf("|             TICKET MANAGEMENT            |\n");
        printf("+------------------------------------------+\n");
        printf("|1. Them chuyen                            |\n");
        printf("|2. Cap nhat thong tin chuyen xe           |\n");
        printf("|3. Dat ve                                 |\n");
        printf("|4. Kiem tra ve                            |\n");
        printf("|5. Liet ke chuyen xe                      |\n");
        printf("|6. Thanh toan ve xe                       |\n");
        printf("|7. Quan li trang thai ve                  |\n");
        printf("|8. Bao cao thong ke va doanh thu          |\n");
        printf("|9. Thoat                                  |\n");
        printf("+------------------------------------------+\n");
        printf("Nhap lua chon (1-9): ");
        
        fgets(choose, sizeof(choose), stdin);
        removeNewline(choose); 

        if (deTrong(choose, 50)){
            printf("Loi khong hop le!\n");
            continue; 
        }

        int isDigit = 1;
        int i;
        for( i = 0; i < strlen(choose); i++){
            if(choose[i] < '0' || choose[i] > '9'){
                isDigit = 0;
                break;
            }
        }
        if(!isDigit){
            printf("Vui long nhap so, khong nhap chu!\n");
            continue;
        }

        choice = atoi(choose);

        if(choice < 1 || choice > 9){
            printf("Lua chon khong hop le (Nhap tu 1-9).\n");
            continue;
        }

        if(choice != 1 && choice != 9 && nTrips == 0){
            printf("Chua co du lieu! Vui long them chuyen xe truoc (Chon so 1).\n");
            continue;
        }
        
        switch(choice){
            case 1:
                themChuyen(trips, &nTrips);
                break;
            case 2:
                updateTrip(trips, nTrips);
                break;
            case 3:
                buyTicket(trips, nTrips, tickets, &nTickets);
                break;
            case 4:
                checkTicket(tickets, nTickets);
                break;
            case 5:
            	listTrips(trips, nTrips);
                break;
            case 6:
            	payTicket(tickets, nTickets);
                break;
            case 7:
                break;
            case 8:
                break;
            case 9:
                printf("Thoat chuong trinh.\n");
                break;
        }
    } while(choice != 9);
    return 0;
}
