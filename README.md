# Structure-oriented Persistent Data Management (DSA PBL)
**Name:** Durjoy Das  
**Course:** B.Tech CSE - Data Science (III Sem)  
**Language:** C Programming  
**Data Structure Used:** Singly Linked List with Binary File Handling (`students_data.dat`)  

## Login Credentials
- **User ID:** `admin`
- **Password:** `admin123`

## Test Cases & Expected Output
### Test Case 1: Authentication
- **Input:** User ID: `admin`, Password: `admin123`
- **Output:** `[SUCCESS] Login Successful! Welcome, Admin.`

### Test Case 2: Student Registration
- **Input:** Choice: `1`, ID: `101`, Name: `Durjoy Das`, Fees: `1500`
- **Output:** `[SUCCESS] Student Registered Successfully!`

### Test Case 3: Fee Payment & Course Allotment
- **Input:** Choice: `2`, ID: `101`, Confirm: `1`, Course: `1 (DS)`
- **Output:** `[SUCCESS] Fees Paid & Course 'DS' Allotted!`

### Test Case 4: Result Declaration
- **Input:** Choice: `3`, ID: `101`, Grade: `1 (Excellent)`
- **Output:** `[SUCCESS] Result 'Excellent' updated for Durjoy Das!`

### Test Case 5: Display Records & Persistent Storage
- **Input:** Choice: `4`
- **Output:** Displays formatted table of registered students with ID, Name, Fees, Status, Course, and Result.
