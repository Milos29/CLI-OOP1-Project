#include "Parser.h"
#include "Command.h"
#include "MyException.h"

std::vector<ParsedCommand> Parser::parse(const std::string& line) {
    std::vector<std::vector<Token>> segments = Tokenizer::tokenize(line);
    if (segments.empty())
        throw NoInputException();

    std::vector<ParsedCommand> commands;
    commands.reserve(segments.size());

    for (size_t i = 0; i < segments.size(); i++) {
        const std::vector<Token>& tokens = segments[i];
        if (tokens.empty())
            throw NoInputException();

        if (tokens[0].type != Token::Type::Word)
            throw NoCommandException(tokens[0].value);

        ParsedCommand cmd;
        cmd.name = tokens[0].value;

        Command::CommandPipePosition pos = Command::commandPipePosition(cmd.name);
        if (pos == Command::CommandPipePosition::None)
            throw NoCommandException(cmd.name);
        if (pos == Command::CommandPipePosition::Only && segments.size() != 1)
            throw CommandPipePositionException();
        if (pos == Command::CommandPipePosition::First && i != 0)
            throw CommandPipePositionException();
        if (pos == Command::CommandPipePosition::Last && i != segments.size() - 1)
            throw CommandPipePositionException();

        bool seenRedirection = false;
        for (size_t j = 1; j < tokens.size(); j++) {
            const Token& tok = tokens[j];
            if (tok.type == Token::Type::IStream) {
                if (i != 0)
                    throw IStreamRedirectionException();

                cmd.inputFile = tok.value;
                seenRedirection = true;
            }
            else if (tok.type == Token::Type::OStream) {
                if (i != segments.size() - 1)
                    throw OStreamRedirectionException();

                cmd.outputFile = tok.value;
                cmd.appendOutput = tok.append;
                seenRedirection = true;
            }
            else {
                if (seenRedirection)
                    throw InvalidArgumentException();

                cmd.args.push_back(tok);
            }
        }

        commands.push_back(std::move(cmd));
    }

    return commands;
}