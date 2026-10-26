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

# DriverPass System Analysis and Design

This repository holds two documents from my CS 255 work on the DriverPass project:

- **Business Requirements Document** (`DriverPass_Business_Requirements_Document.docx`)
- **System Design Document** (`DriverPass_System_Design_Document.pdf`)

## Project Summary

DriverPass is a company started by Liam, the owner, to help people pass their driving test at the DMV. Too many people fail because all they do is study old tests, so DriverPass wanted to offer online classes and practice tests along with on the road lessons. They asked for a web based system, run in the cloud, that handles customer registration, driving lesson reservations (matching each student to a driver, car, and time), three lesson packages, test progress tracking, and role based access for the owner, IT officer, secretary, drivers, and customers. It also needed to keep up with DMV changes and give the owner reports he could download and an activity log showing who made, canceled, or changed a reservation.

## What I Did Well

I think I did best at turning the interview into clear, specific requirements. I pulled out the details Liam and Ian gave (like the two hour lessons, the three packages, the sketch of the main page, and Ian wanting backups and security handled by the host) and made sure each one showed up in the requirements and then in the diagrams. I also did well keeping my documents consistent with each other, so the use cases, class diagram, and reservation diagrams all match what the requirements say. Adjusting my diagrams so they were clean and readable took some work, but it made them much easier to follow.

## What I Would Revise

If I could change one part, I would go back to the nonfunctional requirements in the Business Requirements Document. A few numbers there, like how fast pages should load and how many failed logins lock an account, were my own reasonable guesses and not things the client said. I would confirm them with Liam and Ian, tie them to something measurable, and also add more detail about how the DMV connection should work, since the interview left that part open.

## Understanding the User's Needs

I read through the transcript and listed who would use the system (customers, secretary, drivers, IT officer, owner, plus the DMV and a payment service) and what each one needed to do. Each of those became a use case, a requirement, and eventually classes and steps in the diagrams. For example, Liam's need to know who made or changed a reservation turned into an activity log that gets updated every time a reservation is created, changed, or canceled. It is important to think about the user's needs because a system that does not fit how people actually work will go unused or cost more to fix later. Getting it right at the start saves time and money, and it means the people using it can get their work done.

## How I Approach Designing Software

I start by understanding the problem and the people involved before thinking about the solution. I list the users and what they need, write requirements in plain language, and then use diagrams to check my thinking: use case diagrams for who does what, activity and sequence diagrams for how a process flows, and class diagrams for what information needs to be stored. In the future I would keep using that approach, but I would also review the designs with the client earlier and more often, and think about testing and maintenance from the start so the system is easier to change later.
