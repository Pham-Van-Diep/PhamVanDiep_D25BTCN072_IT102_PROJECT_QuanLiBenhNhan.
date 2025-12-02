#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define MAX 100 // Kich thuoc toi da cua mang Patient va Record
#define PAGE_SIZE 5 // So luong Patient hien thi tren mot trang (phan trang F04)

// CAU TRUC DU LIEU
// Cau truc Patient (Benh nhan)
typedef struct{
	char cardId[10]; 
	char name[50]; 
	char phone[15]; 
	double debt; 
	int visitDays; 
}Patient;

// Cau truc Record (Ho so kham)
typedef struct{
	char recId[20]; 
	char cardId[10]; 
	char date[20]; 
	char status[20]; 
}Record;

//NGUYEN MAU HAM 
// Ham ho tro
int isStringValid(char str[]); // Kiem tra chuoi co hop le (khong rong, khong khoang trang dau)
int isValidName(char name[]); // Kiem tra ten chi chua chu cai va khoang trang
int isValidPhone(char phone[]); // Kiem tra SDT/CCCD co >= 9 chu so va toan so
int findPatientIndexById(Patient *patients, int length, const char *cardId); // Tim index cua benh nhan trong mang Patient bang cardId
int isDateExist(Record *records, int recordLength, const char *cardId, const char *date); // Kiem tra xem benh nhan da co lich kham vao ngay cu the do chua
void generateRecId(char *recId, int recordLength); // Gia lap tao recId tu tang (dang chuoi R001, R002, ...)
int isValidDate(char date[]); // Kiem tra dinh dang ngay (dd/mm/YYYY)
int hasPatientBeenDischargedByRecord(Record *records, int recordLength, const char *cardId); // Kiem tra benh nhan da duoc ghi nhan xuat vien trong Record chua (Dung cho F02)
void deletePatient(Patient *patients, int *length, int index); // Ham ho tro xoa vat ly Patient (dung cho F03)
void sortPatientsByDebt(Patient patients[], int length, int sortOrder); // Ham ho tro sap xep Patient theo debt (dung cho F06)
void printMenu(); // In ra menu chuc nang chinh
int isNoInput(char str[]); // Kiem tra chuoi nhap vao co phai la "no" khong (dung cho F02)


// Chuc nang chinh (F01 - F08)
void createNewPatient(Patient *patients, int *length);   // F01: Them Patient
void updatePatientInfo(Patient *patients, int length, Record *records, int recordLength); // F02: Cap nhat thong tin benh nhan
void dischargePatient(Patient *patients, int *length); // F03: Xuat vien (xoa Patient neu debt = 0)
void showCurrentPatients(Patient *patients, int length); // F04: Hien thi danh sach benh nhan (co phan trang)
void searchPatient(Patient *patients, int length); // F05: Tim kiem benh nhan (theo chuoi con cua name)
void sortByDebt(Patient patients[], int length); // F06: Sap xep danh sach benh nhan (theo debt tang/giam dan)
void createRecord(Patient *patients, int patientLength, Record *records, int *recordLength); // F07: Ghi nhan kham benh (them Record moi)
void viewMedicalHistory(Patient *patients, int patientLength, Record *records, int recordLength); // F08: Xem lich su kham benh cua mot Patient

int main(void){
	int choice=0;
    // patientLength la so luong benh nhan (Patient) hien tai
    int patientLength=0; 
	Patient patients[MAX]; // Mang luu tru Patient
    // recordLength la so luong ho so kham (Record) hien tai
    int recordLength = 0;
    Record records[MAX]; // Mang luu tru Record
    
	char input[MAX]; // Bo dem nhan input tu nguoi dung

	do{
		printMenu();
		int valid_choice = 0;
		// Vong lap kiem tra tinh hop le cua lua chon chuc nang
		do {
		    printf("Nhap vao lua chon cua ban tu 1->9: ");
		    
		    if (fgets(input, sizeof(input), stdin) == NULL) {
		        valid_choice = 0;
		        continue;
		    }
		    input[strcspn(input, "\n")] = 0;
		    
		    // Kiem tra khong duoc de trong hoac co khoang trang o dau
		    if (input[0] == ' ' || input[0] == '\0') {
		        printf("Loi nhap lieu! Khong duoc de trong hoac co khoang trang o dau. Vui long nhap lai.\n");
		        valid_choice = 0;
		        continue;
		    }
		    
		    // Kiem tra co phai la so nguyen hay khong
		    if (sscanf(input, "%d", &choice) != 1) {
		        printf("Loi nhap lieu! Lua chon phai la mot so nguyen. Vui long nhap lai.\n");
		        valid_choice = 0;
		    // Kiem tra lua chon nam trong pham vi [1, 9]
		    } else if (choice < 1 || choice > 9) {
		        printf("Vui long chon lai chuc nang tu 1 den 9!\n");
		        valid_choice = 0;
		    } else {
		        valid_choice = 1;
		    }
		} while (valid_choice == 0); 																							
		
		// Thuc hien chuc nang tuong ung
		switch(choice){
			case 1:{																								
				createNewPatient(patients,&patientLength);
				break;
			}
			case 2:{
				updatePatientInfo(patients, patientLength, records, recordLength);
				break;
			}
			case 3:{
				dischargePatient(patients,&patientLength);
				break;
			}
			case 4:{
				showCurrentPatients(patients,patientLength);
				break;
			}
			case 5:{
				searchPatient(patients,patientLength);
				break;
			}
			case 6:{
				sortByDebt(patients,patientLength);
				break;
			}
			case 7:{
				createRecord(patients, patientLength, records, &recordLength);
				break;
			}
			case 8:{
				viewMedicalHistory(patients, patientLength, records, recordLength);
				break;                 
			}
			case 9:{
				printf("TAM BIET!!!");
				break;
			}
			default:{
				// Case nay thuc te khong xay ra do da kiem tra o vong lap tren
				printf("Vui long chon lai chuc nang 1->9!");
				break;
			}
		}
	}while(choice!=9); // Dieu kien thoat chuong trinh
    return 0; 
}

//DINH NGHIA HAM
// HAM HO TRO
int isStringValid(char str[]) {
    // Kiem tra chuoi rong
    if (str[0] == '\0'){
        return 0;
    }
    // Kiem tra khoang trang o dau
    if (str[0] == ' '){
        return 0;
    }
    return 1;
}

int isValidName(char name[]) {
    int length = strlen(name);
    for (int i = 0; i < length; i++) {
        // Chi cho phep chu cai va khoang trang
        if (!isalpha(name[i]) && name[i] != ' ') {
            return 0; // Khong hop le
        }
    }
    return 1; // Hop le
}

int isValidPhone(char phone[]){
	int length = strlen(phone);
	// Yeu cau CCCD / SDT phai >= 9 chu so
	if(length < 9){
		return 0;
	}
	// Kiem tra toan bo la chu so
	for(int i=0; i<length; i++){
		if(!isdigit(phone[i])){
			return 0;
		}
	}
	return 1;
}

// Ham tim kiem index cua Patient theo cardId
int findPatientIndexById(Patient *patients, int length, const char *cardId) {
    for (int i = 0; i < length; i++) {
        // So sanh chuoi cardId
        if (strcmp(patients[i].cardId, cardId) == 0) {
            return i; // Tra ve index cua benh nhan neu tim thay
        }
    }
    return -1; // Khong tim thay
}

// Kiem tra xem benh nhan da co lich kham vao ngay cu the do chua (Validation F07)
int isDateExist(Record *records, int recordLength, const char *cardId, const char *date) {
    for (int i = 0; i < recordLength; i++) {
        // Kiem tra dung CCCD va dung Ngay kham
        if (strcmp(records[i].cardId, cardId) == 0 && strcmp(records[i].date, date) == 0) {
            return 1; // Da ton tai lich kham (Ngay da bi trung)
        }
    }
    return 0; // Chua co lich kham (Ngay hop le de them)
}

// Ham gia lap tao recId tu tang (dang chuoi)
void generateRecId(char *recId, int recordLength) {
    // recId se co dang R001, R002, ... (Su dung sprintf de tao chuoi)
    // recordLength + 1 la so thu tu
    sprintf(recId, "R%03d", recordLength + 1); 
}

//Ham kiem tra ngay thang phai kiem tra tinh hop le ve mat gia tri
int isValidDate(char date[]) {
    int day, month, year;
    int length = strlen(date);

    // BUOC 1: Kiem tra dinh dang co phai 10 ky tu va co / o vi tri 2 va 5 khong
    if (length != 10 || date[2] != '/' || date[5] != '/') return 0;

    // BUOC 2: Kiem tra tat ca ky tu con lai la so (dat truoc sscanf de tranh loi doc du lieu)
    for (int i = 0; i < length; i++) {
        if (i != 2 && i != 5) { 
            if (!isdigit(date[i])) return 0;
        }
    }
    
    // BUOC 3: Doc ngay, thang, nam tu chuoi
    if (sscanf(date, "%d/%d/%d", &day, &month, &year) != 3) {
        return 0; // Doc khong du 3 gia tri
    }
    
    // BUOC 4: Kiem tra pham vi gia tri cua Thang va Nam
    if (year < 1900 || month < 1 || month > 12) { // Gioi han nam tu 1900 la hop ly
        return 0;
    }
    
    // BUOC 5: Kiem tra nam nhuan (Leap Year)
    int isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    
    // BUOC 6: Kiem tra pham vi gia tri cua Ngay
    if (day < 1) {
        return 0;
    }

    // Kiem tra so ngay toi da theo tung thang
    if (month == 2) { // Thang 2
        if (isLeap) {
            if (day > 29) return 0;
        } else {
            if (day > 28) return 0;
        }
    } else if (month == 4 || month == 6 || month == 9 || month == 11) { // Thang 30 ngay
        if (day > 30) return 0;
    } else { // Cac thang con lai (1, 3, 5, 7, 8, 10, 12) co 31 ngay
        if (day > 31) return 0;
    }

    return 1; // Ngay thang nam hop le
}

// Kiem tra chuoi nhap vao co phai la "no" khong (khong phan biet chu hoa/thuong)
int isNoInput(char str[]) {
    char lower_str[50];
    // Copy va dam bao khong tran bo dem
    strncpy(lower_str, str, 49);
    lower_str[49] = '\0';
    // Chuyen toan bo chuoi ve chu thuong
    for (int i = 0; lower_str[i]; i++) {
        lower_str[i] = tolower(lower_str[i]);
    }
    
    // So sanh voi "no"
    if (strcmp(lower_str, "no") == 0) {
        return 1;
    }
    return 0;
}


// Kiem tra xem benh nhan da duoc ghi nhan xuat vien trong Record chua (Dung cho F02)
int hasPatientBeenDischargedByRecord(Record *records, int recordLength, const char *cardId) {
    for (int i = 0; i < recordLength; i++) {
        // Kiem tra dung CCCD va trang thai la "Xuat vien"
        if (strcmp(records[i].cardId, cardId) == 0 && strcmp(records[i].status, "Xuat vien") == 0) {
            return 1; // Da tim thay trang thai xuat vien
        }
    }
    return 0; // Chua duoc ghi nhan xuat vien
}

// Ham ho tro xoa vat ly (dung cho F03)
void deletePatient(Patient *patients, int *length, int index) {
    if (index < 0 || index >= *length) {
        return; // Khong lam gi neu index khong hop le
    }
    // Dich chuyen cac phan tu sau index len truoc 1 vi tri
    for (int i = index; i < *length - 1; i++) {
        patients[i] = patients[i + 1];
    }
    (*length)--; // Giam so luong phan tu
}

// Ham ho tro sap xep Patient theo debt (dung cho F06)
void sortPatientsByDebt(Patient patients[], int length, int sortOrder) {
    // Su dung thuat toan sap xep noi bot (Bubble Sort)
    for (int i = 0; i < length - 1; i++) {
        for (int j = 0; j < length - i - 1; j++) {
            int swap_needed = 0;

            // sortOrder = 1: Sap tang dan (Neu debt[j] > debt[j+1] thi doi cho)
            if (sortOrder == 1 && patients[j].debt > patients[j+1].debt) {
                swap_needed = 1;
            } 
            // sortOrder = 2: Sap giam dan (Neu debt[j] < debt[j+1] thi doi cho)
            else if (sortOrder == 2 && patients[j].debt < patients[j+1].debt) {
                swap_needed = 1;
            }

            if (swap_needed) {
                // Thuc hien doi cho (swap)
                Patient temp = patients[j];
                patients[j] = patients[j+1];
                patients[j+1] = temp;
            }
        }
    }
}

void printMenu(){
	printf("\n====================MENU======================\n");
	printf("|%-44s|\n","1.Tiep nhan benh nhan moi");
	printf("|%-44s|\n","2.Cap nhap thong tin benh nhan");
	printf("|%-44s|\n","3.Xuat vien");
	printf("|%-44s|\n","4.Hien thi danh sach benh nhan");
	printf("|%-44s|\n","5.Tim kiem benh nhan");
	printf("|%-44s|\n","6.Sap xep danh sach benh nhan");
	printf("|%-44s|\n","7.Ghi nhan kham benh");
	printf("|%-44s|\n","8.Xem lich su kham benh");
	printf("|%-44s|\n","9.Thoat");
	printf("==============================================\n");
}

// CHUC NANG CHINH (F01 - F08)
// F01: Tiep nhan benh nhan
void createNewPatient(Patient *patients, int *length){
	char input[MAX];
	int size = 0; // So luong benh nhan muon them
	int pos_size;
	
	// 1. Vong lap nhap va kiem tra so luong benh nhan muon them (size)
	do{
		pos_size = 0;
		printf("Nhap vao so benh nhan muon tiep nhan: ");
		if(fgets(input, sizeof(input), stdin) == NULL){
			pos_size = 1; 
			continue;
		}
		// Xoa ky tu xuong dong
		input[strcspn(input, "\n")] = 0;
		
		// Kiem tra chuoi nhap khong duoc co khoang trang o dau
		if (input[0] == ' ') {
		    printf("Khong duoc co khoang trang o dau! Vui long nhap lai.\n");
		    pos_size = 1;
		    continue;
		}
		
		// Kiem tra size phai la so nguyen duong va chi doc 1 muc
		if (sscanf(input, "%d", &size) != 1 || size <= 0) {
			// sscanf doc so nguyen tu input va luu vao bien size
		    printf("So luong benh nhan phai la so nguyen duong. Vui long nhap lai.\n");
		    pos_size = 1;
		    continue;
		}
		
		// Kiem tra co du cho trong mang hay khong
		if(*length + size >= MAX){
			printf("Danh sach benh nhan da day! Chi co the them toi da %d benh nhan.\n", MAX - *length);
			pos_size = 1;
		}
	}while(pos_size);
	
	// 2. Vong lap nhap thong tin chi tiet cho tung benh nhan
	for(int i=0; i<size; i++){
		Patient patient;
		int pos;
		printf("\n------Nhap vao thong tin benh nhan thu %d-----\n", *length + 1);
		
		// 2.1. Nhap cardId (CCCD)
		do{
			pos = 0;
			printf("Nhap vao CCCD cua benh nhan (chi nhap so): ");
			fgets(patient.cardId, sizeof(patient.cardId), stdin);
			patient.cardId[strcspn(patient.cardId,"\n")]=0;
			fflush(stdin);
			
			// Kiem tra khong rong va khong khoang trang dau
			if (!isStringValid(patient.cardId)) {
			    printf("Ma benh nhan khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
			    pos = 1;
			    continue; 
			}
			// Kiem tra dinh dang hop le (isValidPhone)
			if(!isValidPhone(patient.cardId)){ 
				printf("CCCD khong hop le! Phai >= 9 chu so va toan so. Vui long nhap lai.\n");
				pos = 1;
				continue;
			}
			// Kiem tra tinh duy nhat (duyet cac benh nhan da co)
			for(int j=0; j<*length; j++){
				if(strcmp(patients[j].cardId, patient.cardId)==0){
					printf("Ma benh nhan da ton tai! Vui long nhap lai!\n");
					pos = 1;
					break;
				}
			}
		}while(pos);
		
		// 2.2. Nhap name (Ten)
		do{
			pos = 0;

			printf("Nhap vao ten cua benh nhan (chi nhap chu): ");
			fgets(patient.name, sizeof(patient.name), stdin);
			patient.name[strcspn(patient.name,"\n")]=0;
			
			// Kiem tra khong rong va khong khoang trang dau
			if (!isStringValid(patient.name)) {
			    printf("Ten benh nhan khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
			    pos = 1;
			    continue;
			} 
			// Kiem tra chi chua chu cai va khoang trang (isValidName)
			if (!isValidName(patient.name)) {
			    printf("Ten benh nhan khong duoc chua so hoac ky tu dac biet! Vui long nhap lai.\n");
			    pos = 1;
			}
		}while (pos);
		
		// 2.3. Nhap phone (SDT)
		do{
			pos=0;
			printf("Nhap vao SDT cua benh nhan: ");
			fgets(patient.phone, sizeof(patient.phone), stdin);
			patient.phone[strcspn(patient.phone,"\n")]=0;
			
			// Kiem tra khong rong va khong khoang trang dau
			if (!isStringValid(patient.phone)) {
			    printf("SDT khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
			    pos = 1;
			// Kiem tra dinh dang hop le (isValidPhone)
			} else if(!isValidPhone(patient.phone)){
				printf("SDT khong hop le! Phai >= 9 chu so va toan so\n");
				pos = 1;
			}
		}while(pos);
		
		// 2.4. Nhap debt (Cong no)
		do{
			pos = 0;
			printf("Nhap vao cong no hien tai: ");
			if(fgets(input, sizeof(input), stdin) == NULL){
				pos = 1; 
				continue;
			}
			input[strcspn(input, "\n")] = 0;
            
			// Kiem tra khong rong va khong khoang trang dau
			if (!isStringValid(input)) {
			    printf("Khong duoc de trong hoac co khoang trang o dau! Vui long nhap lai.\n");
			    pos = 1;
			    continue;
			}
			
			double temp_debt;
			// Kiem tra va doc vao so thuc (sscanf)
			if(sscanf(input, "%lf", &temp_debt) != 1){ 
			    printf("Loi nhap lieu! Cong no phai la so. Vui long nhap lai.\n");
			    pos = 1;
			} else if(temp_debt <= 0){ // Validation: phai > 0 khi tao moi
		        printf("Cong no phai lon hon 0 khi tiep nhan benh nhan moi! Vui long nhap lai.\n");
		        pos = 1;
			}
			else{
			    // Gan gia tri neu hop le
			    patient.debt = temp_debt;
		        pos = 0;
		    }
		}while(pos);
		
		// 2.5. Khoi tao visitDays = 0
		patient.visitDays=0;
		
		// 3. Them benh nhan vao danh sach va cap nhat length
		patients[*length] = patient;
		(*length)++;
		printf("Them benh nhan thanh cong!\n");
	}
}

// F02: Cap nhat thong tin benh nhan
void updatePatientInfo(Patient *patients, int length, Record *records, int recordLength){
    // Kiem tra danh sach rong
    if (length == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long them benh nhan truoc (Chuc nang 1).\n");
        return; 
    }
    
	char id[10], input[MAX];
	int pos;
	int patientIndex = -1;

	// 1. Nhap va kiem tra cardId (CCCD)
	do {
	    pos = 0;
	    printf("Nhap vao CCCD benh nhan muon cap nhap: ");
	    if(fgets(id, sizeof(id), stdin) == NULL){
	        pos = 1;
	        continue;
	    }
	    id[strcspn(id, "\n")] = 0;
	    fflush(stdin);
	    
	    // Kiem tra khong rong va khong khoang trang dau
	    if (!isStringValid(id)) {
	        printf("CCCD khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
	        pos = 1;
	        continue; 
	    }
	    
	    // Tim benh nhan trong danh sach
	    patientIndex = findPatientIndexById(patients, length, id);
	    if (patientIndex == -1) {
	        printf("Khong tim thay ma CCCD nay trong danh sach.\n");
	        return; // Thoat neu khong tim thay
	    }
	} while (pos);
	
	int i = patientIndex;

    // 2. Logic chan cap nhat: Kiem tra neu benh nhan da co Record 'Xuat vien'
    if (hasPatientBeenDischargedByRecord(records, recordLength, id)) {
        printf("\n>> KHONG THE CAP NHAT! Benh nhan da duoc ghi nhan 'XUAT VIEN' qua chuc nang F07.\n");
        return; 
    }
    
    printf("\n(Nhap 'no' neu khong muon cap nhat)\n"); // Huong dan cho phep bo qua

    // 3. Cap nhat name (Ten)
    char new_name[50];
	do{
		pos = 0;
		printf("Nhap vao ten moi cua benh nhan (Hien tai: %s): ", patients[i].name);
		fgets(new_name, sizeof(new_name), stdin);
		new_name[strcspn(new_name,"\n")]=0;
		
		if (isNoInput(new_name)) { // Kiem tra neu nhap 'no'
		    printf("Bo qua cap nhat Ten.\n");
		    break; // Thoat vong lap cap nhat Name
		}

        // Kiem tra tinh hop le
		if (!isStringValid(new_name)) {
			printf("Ten benh nhan khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
			pos = 1;
			continue;
		} 
		if (!isValidName(new_name)) {
			printf("Ten benh nhan khong duoc chua so hoac ky tu dac biet! Vui long nhap lai.\n");
			pos = 1;
		}
	}while (pos);
	
	// Neu khong phai 'no', tien hanh copy ten moi
	if (!isNoInput(new_name)) { 
	    strcpy(patients[i].name, new_name);
	}

	// 4. Cap nhat phone (SDT)
	char new_phone[15];
	do{
		pos = 0;
		printf("Nhap vao SDT moi cua benh nhan (Hien tai: %s): ", patients[i].phone);
		fgets(new_phone, sizeof(new_phone), stdin);
		new_phone[strcspn(new_phone,"\n")]=0;
		
		if (isNoInput(new_phone)) { //Kiem tra neu nhap 'no'
		    printf("Bo qua cap nhat SDT.\n");
		    break; // Thoat vong lap cap nhat Phone
		}
		
		// Kiem tra tinh hop le
		if (!isStringValid(new_phone)) {
		    printf("SDT khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
		    pos = 1;
		    continue;
		} else if(!isValidPhone(new_phone)){
			printf("SDT khong hop le! Phai >= 9 va toan so\n");
			pos = 1;
		}
	}while(pos);
	
	// Neu khong phai 'no', tien hanh copy SDT moi
	if (!isNoInput(new_phone)) { 
	    strcpy(patients[i].phone, new_phone);
	}
	
	// 5. Cap nhat debt (Cong no)
	char new_debt_str[MAX];
	do{
		pos = 0;
		printf("Nhap vao cong no moi (Hien tai: %.1lf): ", patients[i].debt);
		if(fgets(new_debt_str, sizeof(new_debt_str), stdin) == NULL){
			pos = 1; 
			continue;
		}
		new_debt_str[strcspn(new_debt_str, "\n")] = 0;
		
		if (isNoInput(new_debt_str)) { //Kiem tra neu nhap 'no'
		    printf("Bo qua cap nhat Cong no.\n");
		    break; // Thoat vong lap cap nhat Debt
		}
		
		// Kiem tra khong rong va khong khoang trang dau
		if (!isStringValid(new_debt_str)) {
			printf("Khong duoc de trong hoac co khoang trang o dau! Vui long nhap lai.\n");
			pos = 1;
			continue;
		}
		
		double new_debt;
		// Kiem tra va doc vao so thuc (sscanf)
		if(sscanf(new_debt_str, "%lf", &new_debt) != 1){ 
			printf("Loi nhap lieu! Cong no phai la so. Vui long nhap lai.\n");
			pos = 1;
		} else if(new_debt < 0){ // Validation: debt khong duoc am
			printf("Cong no khong duoc am! Vui long nhap lai.\n");
			pos = 1;
		}else{
		    // Chi cap nhat neu du lieu hop le va khong phai 'no'
		    patients[i].debt = new_debt; 
			pos = 0;
		}
	}while(pos);
			
	printf("CAP NHAP THANH CONG!\n");
}

// F03: Xuat vien
void dischargePatient(Patient *patients, int *length){
    // Kiem tra danh sach rong
    if (*length == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long them benh nhan truoc (Chuc nang 1).\n");
        return; 
    }
    
    char id[10];
    int pos;
    int patientIndex = -1;

    // 1. Nhap va tim kiem CCCD
    do {
        pos = 0;
        printf("Nhap CCCD benh nhan can xuat vien: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        fflush(stdin);

        // Kiem tra khong rong va khong khoang trang dau
        if (!isStringValid(id)) {
            printf("CCCD khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
            pos = 1;
            continue;
        }
        
        // Tim index cua benh nhan
        patientIndex = findPatientIndexById(patients, *length, id);
        if (patientIndex == -1) {
            printf("Khong tim thay benh nhan voi CCCD da nhap!\n");
            return; // Thoat neu khong tim thay
        }

    } while (pos);
    
    int i = patientIndex;

    // 2. Kiem tra cong no (Validation F03)
    if (patients[i].debt > 0) {
        printf("Benh nhan con no %.1lf. KHONG CHO PHEP XUAT VIEN VI CONG NO LON HON 0.\n", patients[i].debt);
        printf("Vui long yeu cau benh nhan thanh toan cong no truoc khi xuat vien.\n");
        return; // Thoat neu con no
    }
    
    // 3. Xoa vat ly (Physical Delete)
    // Goi ham ho tro deletePatient
    deletePatient(patients, length, i);
    printf("Da xuat vien thanh cong!\n");
}

// F04: Hien thi danh sach benh nhan (Co phan trang)
void showCurrentPatients(Patient *patients, int length) {
    // 1. Kiem tra danh sach rong
    if (length == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long them benh nhan truoc (Chuc nang 1).\n");
        return;
    }
    
    int activeLength = length; // Tong so benh nhan hien co

    // 2. Tinh toan so trang
    int totalPages = (activeLength + PAGE_SIZE - 1) / PAGE_SIZE;
    int currentPage = 1;
    int choice;
    char input[MAX];

    // 3. Vong lap hien thi va chon trang
    do {
        // Tinh toan chi so bat dau va ket thuc cho trang hien tai
        int start_index = (currentPage - 1) * PAGE_SIZE;	
        int end_index = start_index + PAGE_SIZE;
        // Gioi han end_index khong vuot qua tong so benh nhan
        if (end_index > activeLength) {
            end_index = activeLength;
        }

        // 3.1. In tieu de va danh sach benh nhan tren trang hien tai
        printf("\n========================================================================================\n");
        printf("| %-9s | %-20s | %-12s | %-10s | %-12s |\n", 
               "CCCD", "TEN BENH NHAN", "SDT", "CONG NO", "SO NGAY KHAM");
        printf("========================================================================================\n");
        for (int i = start_index; i < end_index; i++) {
            printf("| %-9s | %-20s | %-12s | %-10.1lf | %-12d |\n",
                   patients[i].cardId, 
                   patients[i].name, 
                   patients[i].phone, 
                   patients[i].debt, 
                   patients[i].visitDays);
        }
        printf("========================================================================================\n");							

        // 3.2. Hien thi thong tin trang va menu lua chon
        printf("Trang %d/%d. (Tong so benh nhan: %d)\n", currentPage, totalPages, activeLength);
        printf("--- Chon trang muon hien thi ---\n");
        for(int i = 1; i <= totalPages; i++){
            printf("  %d: Chon trang %d%s\n", i, i, (i == currentPage) ? " (Trang hien tai)" : "");
        }
        printf("  0: Thoat che do xem\n"); // Lua chon 0: Thoat
        
        // 3.3. Nhap va kiem tra lua chon
        int pos;
        do {
            pos = 0;
            printf("Nhap lua chon cua ban (1-%d hoac 0): ", totalPages);
            if (fgets(input, sizeof(input), stdin) == NULL) {
                pos = 1;
                continue;
            }
            input[strcspn(input, "\n")] = 0;
            
            // Kiem tra dau vao la so nguyen
            if (sscanf(input, "%d", &choice) != 1) {
                printf("Loi nhap lieu! Vui long nhap so nguyen.\n");
                pos = 1;
            } 
            // Kiem tra lua chon nam trong pham vi [0, totalPages]
            else if (choice < 0 || choice > totalPages) {
                printf("Lua chon khong hop le. Vui long chon tu 0 den %d.\n", totalPages);
                pos = 1;
            } else {
                pos = 0;
            }
        } while (pos);

        // 3.4. Xu ly lua chon
        if (choice == 0) {
            break;
        } else {
            currentPage = choice; 
        }

    } while (1); // Vong lap vo han, chi thoat khi choice = 0
    
    printf("\nDa thoat che do xem danh sach benh nhan.\n");
}

// F05: Tim kiem benh nhan (theo chuoi con cua name)
void searchPatient(Patient *patients, int length) {
    // 1. Kiem tra danh sach rong
    if (length == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long them benh nhan truoc (Chuc nang 1).\n");
        return;
    }

    char search_term[50];
    int pos;
    // 2. Vong lap nhap chuoi tim kiem va kiem tra tinh hop le
    do {
        pos = 0;
        printf("\nNhap ten (hoac mot phan ten) benh nhan muon tim kiem (phan biet chu hoa/chu thuong): ");
        // Nhan dau vao tu nguoi dung
        if (fgets(search_term, sizeof(search_term), stdin) == NULL) {
            pos = 1; 
            continue;
        }
        // Xoa ky tu xuong dong
        search_term[strcspn(search_term, "\n")] = 0;
        
        // Kiem tra chuoi tim kiem khong duoc rong va khong co khoang trang o dau
        if (!isStringValid(search_term)) { 
            printf("Chuoi tim kiem khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
            pos = 1;
        }
    } while (pos);

    int found_count = 0; // Bien dem so luong benh nhan tim thay
    Patient found_patients[MAX]; // Mang tam de luu cac benh nhan tim thay

    // 3. Vong lap tim kiem trong danh sach Patient
    for (int i = 0; i < length; i++) {
        // Su dung ham **strstr()** de tim kiem chuoi con
        if (strstr(patients[i].name, search_term) != NULL) {
            // Luu benh nhan tim thay vao mang tam
            found_patients[found_count++] = patients[i];
        }
    }
    
    // 4. In ket qua tim kiem
    if (found_count > 0) {
        printf("\n--- TIM THAY %d BENH NHAN PHU HOP ---\n", found_count);
        // In tieu de bang
        printf("========================================================================================\n");
        printf("| %-9s | %-20s | %-12s | %-10s | %-12s |\n", 
               "CCCD", "TEN BENH NHAN", "SDT", "CONG NO", "SO NGAY KHAM");
        printf("========================================================================================\n");
        
        // In thong tin chi tiet cua cac benh nhan tim thay
        for (int i = 0; i < found_count; i++) {
            printf("| %-9s | %-20s | %-12s | %-10.1lf | %-12d |\n",
                   found_patients[i].cardId, 
                   found_patients[i].name, 
                   found_patients[i].phone, 
                   found_patients[i].debt, 
                   found_patients[i].visitDays);
        }
        printf("========================================================================================\n");
        
    } else {
        // Thong bao neu khong tim thay
        printf("\nKhong tim thay benh nhan nao co ten chua '%s'.\n", search_term);
    }
}

// F06: Sap xep danh sach benh nhan (theo debt)
void sortByDebt(Patient patients[], int length) {
    // 1. Kiem tra danh sach rong
    if (length == 0) {
        printf("Danh sach benh nhan hien dang trong. Khong the sap xep.\n");
        return;
    }

    int sortOrder; // 1: Tang dan, 2: Giam dan
    char input[10];
    int valid_choice = 0;

    // 2. Vong lap chon loai sap xep
    do {
        printf("\n--- SAP XEP DANH SACH BENH NHAN THEO CONG NO ---\n");
        printf("Chon loai sap xep:\n");
        printf("1. Sap tang dan (Thap nhat -> Cao nhat).\n");
        printf("2. Sap giam dan (Cao nhat -> Thap nhat).\n");
        printf("Nhap lua chon cua ban (1 hoac 2): ");
        
        // Nhan dau vao
        if (fgets(input, sizeof(input), stdin) == NULL) {
            continue;
        }
        int len = strcspn(input, "\n");
        input[len] = 0; // Xoa ky tu xuong dong
        
        // Kiem tra dau vao la so 1 hoac 2
        if (sscanf(input, "%d", &sortOrder) == 1 && (sortOrder == 1 || sortOrder == 2) && len > 0) {
            valid_choice = 1; // Hop le
        }
        else {
            printf("Loi nhap lieu! Vui long nhap dung so 1 hoac 2.\n");
            valid_choice = 0;
        }

    } while (valid_choice == 0); // Lap lai neu nhap lieu khong hop le

    // 3. Goi ham ho tro sap xep
    sortPatientsByDebt(patients, length, sortOrder);

    // 4. Thong bao thanh cong
    printf("\nDanh sach benh nhan da duoc sap xep thanh cong!\n");
}

// F07: Ghi nhan kham benh
void createRecord(Patient *patients, int patientLength, Record *records, int *recordLength){
    
    // Kiem tra danh sach Patient rong 
    if (patientLength == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long tiep nhan benh nhan truoc (Chuc nang 1) truoc khi ghi nhan lich kham.\n");
        return; 
    }
    
	char cardId[10];
	char date[20];
	int statusChoice;
	char input[MAX];
	int pos;
	int patientIndex = -1;

	// 1. Nhap va kiem tra cardId (Ma BN khong duoc trong va phai ton tai)
	do {
	    pos = 0;
	    printf("Nhap vao CCCD benh nhan can ghi nhan: ");
	    if(fgets(cardId, sizeof(cardId), stdin) == NULL){
	        pos = 1;
	        continue;
	    }
	    cardId[strcspn(cardId, "\n")] = 0;
	    fflush(stdin);
	    
	    // Kiem tra khong rong va khong khoang trang dau
	    if (!isStringValid(cardId)) {
	        printf("Ma benh nhan khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
	        pos = 1;
	        continue; 
	    }
	    
	    // Tim index cua benh nhan trong mang Patient
	    patientIndex = findPatientIndexById(patients, patientLength, cardId);
	    if (patientIndex == -1) {
	        printf("Khong tim thay benh nhan co ma [%s]\n", cardId); // Bao loi neu khong tim thay
	        pos = 1;
	        continue;
	    }
	} while (pos);
	
	// Kiem tra mang Record co bi day khong
	if (*recordLength >= MAX) {
	    printf("Danh sach Record da day! Khong the them Record moi.\n");
	    return;
	}

	// 2. Nhap va kiem tra ngay kham (Khong trong, dinh dang hop le, khong trung ngay)
	do {
	    pos = 0;
	    printf("Nhap vao ngay kham (dd/mm/YYYY): ");
	    if(fgets(date, sizeof(date), stdin) == NULL){
	        pos = 1;
	        continue;
	    }
	    date[strcspn(date, "\n")] = 0;
	    
	    // Kiem tra dinh dang ngayIC
	    if (!isStringValid(date) || !isValidDate(date)) { 
	        printf("Ngay kham khong duoc de trong va phai co dinh dang hop le (dd/mm/YYYY) HOAC ngay thang khong hop le! Vui long nhap lai.\n");
	        pos = 1;
	        continue;
	    }
	    
	    // Validation: Kiem tra benh nhan da co Record vao ngay nay chua
	    if (isDateExist(records, *recordLength, cardId, date)) {
	        printf("Benh nhan [%s] da duoc ghi nhan vao ngay nay roi. Vui long kiem tra lai!\n", cardId);
	        pos = 1;
	        continue;
	    }
	} while (pos);
    
    // 3. Chon trang thai kham
    do {
        pos = 0;
        printf("\nChon trang thai kham benh:\n");
        printf("1. Tai kham\n");
        printf("2. Theo doi\n");
        printf("3. Xuat vien\n");
        printf("Nhap lua chon (1, 2 hoac 3): ");
        
        // Nhan dau vao
        if (fgets(input, sizeof(input), stdin) == NULL) {
            pos = 1; 
            continue;
        }
        input[strcspn(input, "\n")] = 0;
        
        // Kiem tra dau vao la so nguyen 1, 2, hoac 3
        if (sscanf(input, "%d", &statusChoice) != 1) {
            printf("Loi nhap lieu! Vui long nhap so nguyen (1, 2, hoac 3).\n");
            pos = 1;
        } else if (statusChoice < 1 || statusChoice > 3) {
            printf("Lua chon khong hop le. Vui long chon 1, 2, hoac 3.\n");
            pos = 1;
        }
    } while (pos);

	// 4. Cap nhat Patient va tao Record moi
	
	// Cap nhat visitDays (so ngay kham)
	patients[patientIndex].visitDays++; 
	
	// Tao Record moi
	Record newRecord;
	// Tao recId tu dong
	generateRecId(newRecord.recId, *recordLength);
	// Sao chep cardId va date
	strcpy(newRecord.cardId, cardId);
	strcpy(newRecord.date, date);
	
	// Gan chuoi trang thai tuong ung voi lua chon
	switch (statusChoice) {
        case 1:
            strcpy(newRecord.status, "Tai kham");
            break;
        case 2:
            strcpy(newRecord.status, "Theo doi");
            break;
        case 3:
            strcpy(newRecord.status, "Xuat vien");
            break;
        default:
            strcpy(newRecord.status, "Khac");
            break;
    }
	
	// Luu record moi vao cuoi danh sach Record
	records[*recordLength] = newRecord;
	(*recordLength)++; // Tang so luong Record hien tai
	
	// Thong bao thanh cong
	printf("Ghi nhan lich kham thanh cong\n");
}

// F08: Xem lich su kham benh (View Medical History)
void viewMedicalHistory(Patient *patients, int patientLength, Record *records, int recordLength) {

    // Kiem tra danh sach Patient rong 
    if (patientLength == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Khong the xem lich su kham benh.\n");
        return; 
    }
    
    char cardId[10];
    int pos;
    int patientIndex = -1;

    // 1. Nhap va kiem tra cardId (Validation F08)
    do {
        pos = 0;
        printf("Nhap vao CCCD benh nhan can xem lich su: ");
        if(fgets(cardId, sizeof(cardId), stdin) == NULL){
            pos = 1;
            continue;
        }
        cardId[strcspn(cardId, "\n")] = 0;
        fflush(stdin);
        
        // Ma benh nhan khong duoc trong
        if (!isStringValid(cardId)) {
            printf("Ma benh nhan khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
            pos = 1;
            continue; 
        }
        
        // Phai ton tai trong danh sach benh nhan (Patient)
        patientIndex = findPatientIndexById(patients, patientLength, cardId);
        if (patientIndex == -1) {
            printf("Ma benh nhan [%s] khong ton tai trong danh sach Patient.\n", cardId);
            pos = 1;
            continue;
        }
    } while (pos);

    // BUOC 2: Duyet va DEM cac Record phu hop, luu vao mang tam
    printf("\n--- LICH SU KHAM BENH CUA BENH NHAN [%s] - %s ---\n", 
           cardId, patients[patientIndex].name);

    int found_count = 0; // Bien dem so Record tim thay
    Record found_records[MAX]; // Mang tam de luu cac ban ghi tim thay
    
    // Duyet toan bo mang Record va luu vao mang tam
    for (int i = 0; i < recordLength; i++) {
        // So sanh cardId cua Record voi cardId nguoi dung nhap
        if (strcmp(records[i].cardId, cardId) == 0) {
            found_records[found_count] = records[i]; // Luu vao mang tam
            found_count++;
        }
    }
    
    // BUOC 3: KIEM TRA va IN KET QUA/BANG
    if (found_count == 0) {
        // Neu khong co ban ghi nao, chi in thong bao
        printf("Benh nhan [%s] chua co lich su kham benh nao duoc ghi nhan.\n", cardId);
    } else {
        // Neu co ban ghi, in bang
        printf("=========================================================\n");
        printf("| %-8s | %-12s | %-15s |\n", "ID Rec", "Ngay kham", "Trang thai");
        printf("=========================================================\n");

        // In cac dong du lieu tu mang tam
        for (int i = 0; i < found_count; i++) {
            printf("| %-8s | %-12s | %-15s |\n",
                   found_records[i].recId, 
                   found_records[i].date, 
                   found_records[i].status); 
        }
        
        printf("=========================================================\n");
        printf("Tong cong: %d lan kham da duoc ghi nhan.\n", found_count);
    }
}