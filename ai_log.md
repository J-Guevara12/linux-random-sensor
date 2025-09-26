# Prompt history
Unfortunately, as I'm using gemini CLI and there's not currently a way to export the conversation history (Issue #4205) when it's not saved properly (I had OS failure during the conversation), I wasn't able to retrieve the conversation logs.

# Prompt strategy
The strategy to develop this application leveraging Gemini CLI AI Agent consisted in:
1. Let it read `assignment.md` file to have the full context of the requirements.
2. Provide guidelines to the AI on the approach it had to take when coding (proper documentation, well defined interfaces)
3. Make the AI Agent write each module one by one.
4. Do manual assesment and review of the generated code.
5. Perform any improvement as it was seen fit.
6. Make the AI re-read the code to update itself from any manual change and document it.

# Key insights
**Over extent of the agent**
* As the AI agent had the full context of the assignment, there were some times when it went over the requirements, modifying already commited files or modyfing things that were never explicitly requested.
* A key of the approach was the manual inspection to avoid overwriting the well functioning code and documentation.

**Lack of context**
* Even though the agent said that ther were 90% of context left, sometimes it forgot the implementation of a certain module, calling it in a wrong way or mading up a new name.
* The manual inspection of the generated contet was key again to assert the quality of the code.

**Perceived benefits**
* In tasks that may be trivial but cumbersome for a seasoned developer (.h file definitions, generation of a proper Makefile) the AI agent shines, providing acceptable output in a fraction of time.
* Sometimes, specially when documenting, the AI model can provide a broader viewpoint, making insights that were not tought first by the developer.
