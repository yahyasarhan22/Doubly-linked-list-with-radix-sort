// NAME: Yahya sarhan                     ID: 1221858                              SEC:3
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
typedef struct node *district;
typedef struct node1 *town;
district insert_last_dis(char *, district);
void insert(char *dis1, char *tow1, int pop1, district l);
void insert_last_town_and_popultion(char *tow1, int pop1, district l);
void print_befor_sorting(district L);
struct node // node for districts
{
    district up;
    district down;
    town next;
    int population;
    char district_name[50];
};
struct node1 // node for towns
{
    town next;
    town previous;
    int popultion;
    char town_name[50];
};
town MakeEmpty_town(town L)
{
    L = (town)malloc(sizeof(struct node1));
    if (L == NULL)
    {
        printf("Out of Memory!!.");
        exit(1);
    }
    L->next = NULL;
    L->previous = NULL;
    return L;
}
district MakeEmpty_dis(district L)
{
    L = (struct node *)malloc(sizeof(struct node));
    if (L == NULL)
    {
        printf("Out of Memory!!.");
        exit(1);
    }
    L->next = NULL;
    L->down = NULL;
    L->up = NULL;
    return L;
}
void Display()
{
    printf("1. Load the input file (Palestinian districts and their town with population).\n");
    printf("2. Print the loaded information before sorting (as in the input file format).\n");
    printf("3. Sort the districts alphabetically using Radix sort.\n");
    printf("4. Sort the towns for each district based on population in ascending order.\n");
    printf("5. Print the sorted information.\n");
    printf("6. Add a new district to the list of sorted districts (and sort the list).\n");
    printf("7. Add a new town to a certain district.\n");
    printf("8. Delete a town from a specific district.\n");
    printf("9. Delete a complete district; here, you must delete all towns belonging to that districtbefore deleting it.\n");
    printf("10.Calculate the population of Palestine, the max and min town population.\n");
    printf("11.Print the districts and their total population (without towns details).\n");
    printf("12.Change the population of a town, after prompting the user to enter the district name.\n");
    printf("13.Save to output file.\n");
    printf("14.Exit\n");
}
void cut(char *words, district l)
{

    char *dis1;
    char *tow1;
    char *pop1;

    dis1 = strtok(words, "|");
    tow1 = strtok(NULL, "|");
    pop1 = strtok(NULL, "|");

    int x = atoi(pop1);
    insert(dis1, tow1, x, l);
}
char words[1000][50]; /*declare a global array to store maximum 1000 strings of length 50*/
void Load_File(district d)
{
    FILE *input;

    input = fopen("districts.txt", "r");
    if (input == NULL)
    {
        printf("Failed to open file. This File does not exist.\n");
    }
    else
    {
        char array[10000];
        int i = 0, length = 0, pos = 1;
        while (fgets(array, sizeof(array), input))
        {
            /*reading line by line and store each string in words.*/
            length = strlen(array);
            if (length > 50)
            {
                printf("\nThe string No.%d does not match the terms of the program, length must be less than or equal to 50 characters.\n", pos++);
                continue;
            }

            strcpy(words[i], array);
            cut(words[i], d);
            i++;
            pos++;
        }
    }
    fclose(input);
}
void print_befor_sorting(district d)
{
    district ptr = d->down;
    town s = ptr->next;
    while (ptr != NULL)
    {
        if (s != NULL)
        {
            printf("%s | %s | %d\n", ptr->district_name, s->town_name, s->popultion);
            s = s->next;
        }
        else
        {
            ptr = ptr->down;
            if (ptr != NULL)
            {
                s = ptr->next;
            }
        }
    }
}
district Find_districts(char *dis, district l)
{
    if (l->down == NULL)
    {
        return NULL;
    }
    else
    {
        district ptr = l->down;
        while (ptr != NULL)
        {
            if ((strcmp(ptr->district_name, dis)) == 0)
            {
                return ptr;
            }
            ptr = ptr->down;
        }
        return ptr;
    }
}
void insert(char *dis1, char *tow1, int pop1, district l)
{
    district d = Find_districts(dis1, l);
    if (d == NULL)
    {
        district temp = (district)malloc(sizeof(struct node));
        district ptr = l;
        while (ptr->down != NULL)
        {
            ptr = ptr->down;
        }
        ptr->down = temp;
        temp->up = ptr;
        temp->down = NULL;
        temp->population = 0;
        temp->next = NULL;
        strncpy(temp->district_name, dis1, sizeof(temp->district_name));
        insert_last_town_and_popultion(tow1, pop1, temp);
    }
    else
    {
        insert_last_town_and_popultion(tow1, pop1, d);
    }
}
district insert_last_dis(char *dis1, district l)
{
    district temp = (district)malloc(sizeof(struct node));
    district ptr = l;
    while (ptr->down != NULL)
    {
        ptr = ptr->down;
    }
    ptr->down = temp;
    temp->up = ptr;
    temp->down = NULL;
    temp->population = 0;
    strncpy(temp->district_name, dis1, sizeof(temp->district_name));
    return temp;
}
void insert_last_town_and_popultion(char *tow1, int pop1, district l)
{
    town temp = (town)malloc(sizeof(struct node1));
    if (l->next == NULL)
    {
        l->next = temp;
        temp->previous = NULL;
    }
    else
    {
        town t = l->next;
        while (t->next != NULL)
        {
            t = t->next;
        }
        t->next = temp;
        temp->previous = t;
    }
    temp->next = NULL;
    temp->popultion = pop1;
    
    strncpy(temp->town_name, tow1, sizeof(temp->town_name));
}
void insert_new_district(char *dis1, district l)
{
    district d = Find_districts(dis1, l);
    if (d == NULL)
    {
        district temp = (district)malloc(sizeof(struct node));
        district ptr = l;
        while (ptr->down != NULL)
        {
            ptr = ptr->down;
        }
        ptr->down = temp;
        temp->up = ptr;
        temp->down = NULL;
        temp->population = 0;
        temp->next = NULL;
        strncpy(temp->district_name, dis1, sizeof(temp->district_name));
    }
    else
    {
        printf("the district already exists.\n");
    }
}
void insert_new_town(char *tow, int pop, char *dis, district l)
{
    district d = Find_districts(dis, l);
    if (d == NULL)
    {
        printf("There is no district with this name.\n");
        return;
    }
    else
    {
        town s = d->next;
        town temp = (town)malloc(sizeof(struct node1));
        if (temp == NULL)
        {
            printf("Memory allocation failed.\n");
            return;
        }
        strncpy(temp->town_name, tow, sizeof(temp->town_name) - 1);
        temp->town_name[sizeof(temp->town_name) - 1] = '\0';
        temp->popultion = pop;
        temp->next = NULL;

        if (s == NULL)
        {
            temp->previous = NULL;
            d->next = temp;
        }
        else
        {
            while (s->next != NULL)
            {
                s = s->next;
            }
            temp->previous = s;
            s->next = temp;
        }
    }
}
town Find_town(char *tow, district d)
{
    town a = d->next;
    while (a != NULL)
    {
        if ((strcmp(a->town_name, tow)) == 0)
        {
            return a;
        }
        a = a->next;
    }
    return a;
}
void delete_town(char *tow, char *dis, district l)
{
    district d = Find_districts(dis, l);
    if (d == NULL)
    {
        printf("there is no districts like this name.\n");
        return;
    }
    else
    {
        town t = Find_town(tow, d);
        if (t == NULL)
        {
            printf("there is no town like this name to delete.\n");
            return;
        }
        if (t->previous == NULL)
        {
            d->next = t->next;
            if (t->next != NULL)
                t->next->previous = NULL;
        }
        else
        {
            t->previous->next = t->next;
            if (t->next != NULL)
                t->next->previous = t->previous;
        }

        free(t);
    }
}
void delete_district(char *dis, district l)
{
    district d = Find_districts(dis, l);
    if (d == NULL)
    {
        printf("there is no district like this name to delet.\n");
        return;
    }
    else
    {
        town temp = d->next;
        town ptr;
        while (temp != NULL)
        {
            ptr = temp->next;
            free(temp);
            temp = ptr;
        }
        if (d->up != NULL)
        {
            d->up->down = d->down;
        }
        if (d->down != NULL)
        {
            d->down->up = d->up;
        }
        free(d);
    }
}
void total_popultion(district d)
{
    int min = 1000000;
    int max = 0;
    int total_pop = 0;

    if (d->down == NULL)
    {
        printf("There are no districts.\n");
        return;
    }

    district ptr = d->down;
    while (ptr != NULL)
    {
        town s = ptr->next;
        while (s != NULL)
        {
            total_pop += s->popultion;
            if (s->popultion < min)
            {
                min = s->popultion;
            }
            if (s->popultion > max)
            {
                max = s->popultion;
            }
            s = s->next;
        }
        ptr = ptr->down;
    }

    printf("\nThe total population is: %d\n", total_pop);
    printf("The maximum population of a town is: %d\n", max);
    printf("The minimum population of a town is: %d\n", min);
}
void print_district_pop(district d)
{
    if (d->down == NULL)
    {
        printf("there is no districts");
        return;
    }
    else
    {
        district ptr = d->down;
        while (ptr != NULL)
        {
            town s = ptr->next;
            int total_pop = 0;
            while (s != NULL)
            {
                total_pop += s->popultion;
                s = s->next;
            }
            printf("the district name is:%s\tthe popultion is:%d\n", ptr->district_name, total_pop);
            ptr = ptr->down;
        }
    }
}
void change_popultion(char *dis, char *tow, int pop, district d)
{
    if (d->down == NULL)
    {
        printf("there is no district.\n");
        return;
    }
    else
    {
        district ptr = Find_districts(dis, d);
        if (ptr == NULL)
        {
            printf("there is no district like this name.\n");
            return;
        }
        else
        {
            town s = Find_town(tow, ptr);
            if (s == NULL)
            {
                printf("there is no town like this name.\n");
                return;
            }
            else
            {
                s->popultion = pop;
            }
        }
    }
}
int total_pop_dis(district ptr)
{
    town s = ptr->next;
    int total_pop = 0;
    while (s != NULL)
    {
        total_pop += s->popultion;
        s = s->next;
    }
    return (total_pop);
}
void save_output(district d)
{
    FILE *file_pointer;
    file_pointer = fopen("sorted_districts.txt", "w");
    if (file_pointer == NULL)
    {
        printf("Unable to open file.\n");
        return;
    }
    district ptr = d->down;
    town s;

    while (ptr != NULL)
    {
        int x = total_pop_dis(ptr);
        fprintf(file_pointer, "%s District, Population = %d\n", ptr->district_name, x);

        s = ptr->next;

        while (s != NULL)
        {
            fprintf(file_pointer, "%s %d\n", s->town_name, s->popultion);
            s = s->next;
        }
        ptr = ptr->down;
    }
}
void sort_town(district d)
{
    if (d->down == NULL)
    {
        printf("there is no districts.\n");
        return;
    }
    else
    {
        district ptr = d->down;
        while (ptr != NULL)
        {
            town current = NULL, index = NULL;
            int temp_pop;
            char temp_town[50];
            current = ptr->next;
            while (current != NULL) // current->next
            {
                index = current->next;
                while (index != NULL)
                {
                    if (current->popultion > index->popultion)
                    {
                        temp_pop = current->popultion;
                        strncpy(temp_town, current->town_name, sizeof(temp_town));
                        //
                        current->popultion = index->popultion;
                        strncpy(current->town_name, index->town_name, sizeof(current->town_name));
                        //
                        index->popultion = temp_pop;
                        strncpy(index->town_name, temp_town, sizeof(index->town_name));
                    }
                    index = index->next;
                }
                current = current->next;
            }
            ptr = ptr->down;
        }
    }
}
void print_after_sorting(district d)
{
    district ptr = d->down;
    town s;
    while (ptr != NULL)
    {
        int x = total_pop_dis(ptr);
        printf("%s District, Population = %d\n", ptr->district_name, x);
        s = ptr->next;
        while (s != NULL)
        {
            printf("%s, %d\n", s->town_name, s->popultion);
            s = s->next;
        }
        ptr = ptr->down;
    }
}
int Size(district L)
{
    district p;
    int cont = 0;
    p = L->down;
    while (p != NULL)
    {
        cont++;
        p = p->down;
    }
    return cont;
}
int max_letter(district d)
{
    district p = d->down;
    size_t max = strlen(p->district_name);
    p = p->down;
    while (p != NULL)
    {
        if (strlen(p->district_name) > max)
        {
            max = strlen(p->district_name);
        }
        p = p->down;
    }
    return max;
}
void Radixsort(district d)
{
    district s[27];
    for (int i = 0; i < 27; i++)
    {
        s[i] = MakeEmpty_dis(NULL);
    }

    for (int i = max_letter(d) - 1; i >= 0; i--)
    {
        district ptr = d->down;
        while (ptr != NULL)
        {
            if (ptr->district_name[i] == '\0')
            {
                district last = s[0];
                while (last->down != NULL)
                {
                    last = last->down;
                }
                last->down = ptr;
                ptr = ptr->down;
                last->down->down = NULL;
                continue;
            }

            int value = 0;
            // a-z (small) ;
            if (ptr->district_name[i] >= 97 && ptr->district_name[i] <= 122)
            {
                value = (ptr->district_name[i]) - 96;
            }
            // A-Z (Capital) ;
            else if (ptr->district_name[i] >= 65 && ptr->district_name[i] <= 90)
            {
                value = (ptr->district_name[i]) - 64;
            }

            district last = s[value];
            while (last->down != NULL)
            {
                last = last->down;
            }
            last->down = ptr;
            ptr = ptr->down;
            last->down->down = NULL;
            continue;
        }
        d->down = NULL;
        for (int i = 0; i < 27; i++)
        {
            district temp = s[i]->down;
            while (temp != NULL)
            {
                district last = d;
                while (last->down != NULL)
                {
                    last = last->down;
                }
                last->down = temp;
                temp = temp->down;
                last->down->down = NULL;
            }
        }
        for (int i = 0; i < 27; i++)
        {
            s[i]->down = NULL;
        }
    }
}
int main()
{
    char new_district[50];
    char new_town[50];
    char witch_dis[50];
    int pop = 0;

    int loaded = 0;   // flag to load file
    int sort_dis = 0; // flag to sort disrticts
    int sort_tow = 0; // falg to sort towns
    district d = MakeEmpty_dis(NULL);
    int op = 0;
    do
    {
        printf("please enter any opretaion.\n\n");
        Display();
        scanf("%d", &op);
        switch (op)
        {
        case 1:
            Load_File(d);
            loaded = 1;
            printf("\nThe load are compleated.\n");
            break;
        case 2:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            print_befor_sorting(d);
            break;
        case 3:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            Radixsort(d);
            sort_dis = 1;
            break;
        case 4:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            sort_town(d);
            sort_tow = 1;
            break;
        case 5:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            if (sort_dis == 0 || sort_tow == 0)
            {
                printf("Error: Not sorted data.\n");
                break;
            }

            print_after_sorting(d);
            break;
        case 6:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            if (sort_dis == 0)
            {
                printf("Error: Not sorted district.\n");
                break;
            }

            printf("please enter the name of district.\n");
            scanf("%s", new_district);
            insert_new_district(new_district, d);
            Radixsort(d);
            printf("Insert new district done.\n");
            break;
        case 7:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            printf("Enter the name of the city,the popultion and in which district it's located.\n");
            scanf("%s %d %s", new_town, &pop, witch_dis);
            insert_new_town(new_town, pop, witch_dis, d);
            break;
        case 8:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            printf("Enter the name of town do you want to delete and which district.\n");
            scanf("%s %s", new_town, witch_dis);
            delete_town(new_town, witch_dis, d);
            break;
        case 9:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            printf("Enter the name of district you want to delete it.\n");
            scanf("%s", new_district);
            delete_district(new_district, d);
            break;
        case 10:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            total_popultion(d);
            break;
        case 11:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            print_district_pop(d);
            break;
        case 12:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            printf("enter the name of district ,name of town, and the number of new poplution.\n");
            scanf("%s %s %d", new_district, new_town, &pop);
            change_popultion(new_district, new_town, pop, d);
            break;
        case 13:
            if (loaded == 0)
            {
                printf("Error: File not loaded.\n");
                break;
            }
            save_output(d);
            break;
        case 14:
            printf("good bye.\n");
            return 0;
            break;
        default:
            printf("the opertion invalid ,try again.\n");
            break;
        }
    } while (op != 14);
    return 0;
}
