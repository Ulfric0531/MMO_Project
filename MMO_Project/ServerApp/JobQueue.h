#pragma once
class Job
{
public:

private:
};

class JobQueue
{
public:
	JobQueue();
	~JobQueue();
private:
	queue<Job*> _frontQueue;
	queue<Job*> _backQueue;
};

