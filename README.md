# CS-Portfolio
This portfolio is for all things related to my Bachelors in Computer Science. All works and code is my own unless commented otherwise.

# CS-250: Software Development Lifecycle — SNHU Travel Project

This portfolio contains my Sprint Review and Retrospective from the SNHU Travel
project, where I applied the Scrum-Agile framework across the software development
lifecycle while taking on the roles of Scrum Master, Product Owner, developer,
and tester.

## How do I interpret user needs and implement them into a program? How does creating "user stories" help with this?

I interpret user needs by starting from the user's goal rather than a technical
feature list. On the SNHU Travel project, needs were captured as user stories
("As a frequent traveler, I want to browse destinations with photos and pricing
so that I can quickly find trip ideas"), each with explicit acceptance criteria.
User stories help because they keep the *who* and the *why* attached to every
requirement, and the acceptance criteria give an objective test for when the
need is actually met, so the Product Owner can verify each story against real,
working software instead of assumptions.

## How do I approach developing programs? What agile processes do I hope to incorporate into my future development work?

I approach development iteratively: build a small working increment, get
feedback, and adjust, rather than trying to specify everything up front. Going
forward I plan to keep using sprint planning to scope work realistically, the
daily scrum to surface blockers early, a definition of done that includes
testing and code review, and retrospectives to keep improving the process
itself. The SNHU Travel project showed me the value of this firsthand — when
the client pivoted from a Top Ten Destinations feature to Detailed Wish Lists,
the change was absorbed in a single replanning session and earlier work was
reused instead of thrown away.

## What does it mean to be a good team member in software development?

A good team member communicates briefly and specifically, makes their work
visible, asks for help the moment they are
blocked, and gives feedback about the work rather than the person. It also
means respecting the boundaries of each role, while staying flexible enough
to pair up and help when something threatens the sprint goal.

# CS-230: Operating Platforms — The Gaming Room

This portfolio contains my completed software design document for The Gaming
Room, a client seeking to take their game *Draw It or Lose It* beyond a single
platform.

## Briefly summarize The Gaming Room client and their software requirements.

The Gaming Room offers Draw It or Lose It, a team-based drawing and guessing
game, exclusively as an Android application. They hired us to design a
web-based version that serves users across Windows, macOS, Linux, and mobile
devices. Key requirements: a game supports one or more teams, teams support
multiple players, game and team names must be unique, and only one instance of
the game service may exist in memory at a time, with unique identifiers for
every game, team, and player.

## What did you do particularly well in developing this documentation?

I think my strongest work was connecting design decisions back to specific
requirements. The design constraints section doesn't just name the singleton
and iterator patterns, it explains that the singleton in GameService exists
because of the one-instance-in-memory requirement, and the iterator in
addGame(), addTeam(), and addPlayer() exists because names must be unique. The
platform evaluation also weighed real trade-offs rather than listing generic pros and
cons.

## What about the process of working through a design document did you find helpful when developing the code?

The domain model made coding almost mechanical. Because the UML diagram already
established that Game, Team, and Player extend a common Entity base class
holding the id and name, the shared attributes and accessors were written once
and reused. Having the aggregation hierarchy on paper first meant the code's structure mirrored the client's
requirements directly instead of being invented at the keyboard.

## If you could choose one part of your work on these documents to revise, what would you pick? How would you improve it?

I would revise how the design handles concurrency. The document notes that
shared state in the singleton must be "managed carefully," but it stops short
of specifying a mechanism. I would improve it by specifying thread-safe
collections or synchronized access to the service's lists and ID counters,
since a web based game will have many clients modifying shared state
simultaneously.

## How did you interpret the user's needs and implement them into your software design? Why is it so important to consider the user's needs when designing?

I treated each stated need as something the design had to visibly enforce. The
need to check whether a name is taken became the iterator based lookup before
any instance is created; the need for consistent state across all connected
users became the singleton service with unique IDs. Considering user needs is
critical because the design document is what the client approves and what
drives cost decisions, as I noted in the executive summary, hosting and
hardware choices follow from these design decisions, so a design that misreads
the user's needs gets expensive to undo.

## How did you approach designing software? What techniques or strategies would you use in the future to analyze and design a similar software application?

I worked from requirements outward: business requirements first, then the
constraints they impose, then a domain model that satisfies both, and finally
platform recommendations justified against the model. The techniques I'd reuse
are UML class modeling to expose structure before coding, design patterns as a
shared vocabulary for solving recurring problems, and
holistic platform evaluation, comparing operating platforms on server side
fit, client-side reach, tooling, and total cost rather than on familiarity.

CS 300 ABCU Advising Assistance Program

A command line C++ program that helps academic advisors at ABCU look up courses and print a sorted course list. It reads a course data file into a binary search tree and lets an advisor print every course in alphanumeric order or look up one course with its prerequisites.

What was the problem you were solving in the projects for this course?

ABCU's advisors needed a fast way to work with their computer science course data. The file lists each course with its title and zero or more prerequisites, and the advisors needed two things from it: a sorted list of every course, and the title and prerequisites for any single course. They load the data once at the start of the day, then print the list and search for courses all day. The real problem was picking a way to store the data that fits that pattern, then writing a program around it.

How did you approach the problem? Consider why data structures are important to understand.

I started by comparing three structures: a vector, a hash table, and a binary search tree. For each one I wrote pseudocode and a Big O analysis of reading the file, checking prerequisites, searching, and printing in order. The vector has to be sorted before it prints and again after every change. The hash table is quick for a single lookup but has no order, so every printed list needs a copy and a sort, and collisions slow it down. The binary search tree keeps courses in order as they are added, so an in order traversal prints the sorted list with no extra sort, and a search takes about log n steps on average. That matched how advisors use the program, so I recommended the tree and built Project Two with it.

Data structures matter because the choice decides how fast the program runs and how much work it takes to keep it correct. The same data can be easy or painful to work with depending on where it lives.

How did you overcome any roadblocks you encountered while going through the activities or project?

The first one was the prerequisite check. The file is not in order, so a course can list a prerequisite that appears later in the file. I solved that by reading and storing every course first, then making a second pass that checks each prerequisite exists and removes any course that does not. Another was messy data, like trailing commas, blank lines, duplicate courses, and lines missing a title, so the parser trims fields, skips empty ones, and prints an error message instead of crashing. I also revised my pseudocode and analysis after instructor feedback, especially around the cost of sorting and the nested loop in the prerequisite check, which made the final analysis more accurate. When something did not work, I tested small pieces on their own and then ran the whole menu with good and bad input.

How has your work on this project expanded your approach to designing software and developing programs?

I now plan before I code. Writing pseudocode and working out the runtime for each option first meant the design choice was based on real numbers instead of what felt easiest to write. I also think more about how a program will actually be used. Advisors load once and search often, and that shaped the whole design. I think about bad input from the start now too, and about how the program will behave with far more data than the sample file.

How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

I split the program into small functions that each do one job, like parsing a line, validating prerequisites, loading the file, and printing a course. That makes each part easy to test and change. I used clear names and in line comments so someone else can follow the code, and I kept the tree's internals private behind a few public methods. The course data lives in a Course struct, so adding a new field later means changing one place. Cleaning up memory in the destructor and handling errors in one consistent way also made the code safer to change down the road.
